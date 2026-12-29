#include "machine.hpp"
namespace pcode::integer {
Transfer fn_7f0b40(Machine& m,u32 pc){
switch(pc){
case 0x7f0b40:goto L7f0b40;
case 0x7f0b48:goto L7f0b48;
case 0x7f0b55:goto L7f0b55;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f0b40:
// guest 0x7f0b40
{
Step s(m,0x7f0b40,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f0b41
{
Step s(m,0x7f0b41,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f0b43
{
Step s(m,0x7f0b43,5);
return s.call(0x7f0b40,0x7f05f0,0x7f0b48);
}
L7f0b48:
// guest 0x7f0b48
{
Step s(m,0x7f0b48,5);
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
// guest 0x7f0b4d
{
Step s(m,0x7f0b4d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f0b58;
}
// guest 0x7f0b4f
{
Step s(m,0x7f0b4f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f0b50
{
Step s(m,0x7f0b50,5);
return s.call(0x7f0b40,0x694fc6,0x7f0b55);
}
L7f0b55:
// guest 0x7f0b55
{
Step s(m,0x7f0b55,3);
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
L7f0b58:
// guest 0x7f0b58
{
Step s(m,0x7f0b58,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f0b5a
{
Step s(m,0x7f0b5a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f0b5b
{
Step s(m,0x7f0b5b,3);
return s.ret(4);
}
}
Transfer fn_7f1370(Machine& m,u32 pc){
switch(pc){
case 0x7f1370:goto L7f1370;
case 0x7f13ae:goto L7f13ae;
case 0x7f13d4:goto L7f13d4;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f1370:
// guest 0x7f1370
{
Step s(m,0x7f1370,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f1373
{
Step s(m,0x7f1373,2);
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
// guest 0x7f1375
{
Step s(m,0x7f1375,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f137b;
}
// guest 0x7f1377
{
Step s(m,0x7f1377,2);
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
// guest 0x7f1379
{
Step s(m,0x7f1379,2);
s.retire();
goto L7f1383;
}
L7f137b:
// guest 0x7f137b
{
Step s(m,0x7f137b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f137e
{
Step s(m,0x7f137e,2);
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
// guest 0x7f1380
{
Step s(m,0x7f1380,3);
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
L7f1383:
// guest 0x7f1383
{
Step s(m,0x7f1383,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f1384
{
Step s(m,0x7f1384,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f1388
{
Step s(m,0x7f1388,2);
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
// guest 0x7f138a
{
Step s(m,0x7f138a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f138b
{
Step s(m,0x7f138b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f13b3;
}
// guest 0x7f138d
{
Step s(m,0x7f138d,2);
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
// guest 0x7f138f
{
Step s(m,0x7f138f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f1395;
}
// guest 0x7f1391
{
Step s(m,0x7f1391,2);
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
// guest 0x7f1393
{
Step s(m,0x7f1393,2);
s.retire();
goto L7f139d;
}
L7f1395:
// guest 0x7f1395
{
Step s(m,0x7f1395,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f1398
{
Step s(m,0x7f1398,2);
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
// guest 0x7f139a
{
Step s(m,0x7f139a,3);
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
L7f139d:
// guest 0x7f139d
{
Step s(m,0x7f139d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f13a0
{
Step s(m,0x7f13a0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7f13a4
{
Step s(m,0x7f13a4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13a5
{
Step s(m,0x7f13a5,2);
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
// guest 0x7f13a7
{
Step s(m,0x7f13a7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13a8
{
Step s(m,0x7f13a8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13a9
{
Step s(m,0x7f13a9,5);
return s.call(0x7f1370,0x7f0f30,0x7f13ae);
}
L7f13ae:
// guest 0x7f13ae
{
Step s(m,0x7f13ae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f13af
{
Step s(m,0x7f13af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f13b0
{
Step s(m,0x7f13b0,3);
return s.ret(8);
}
L7f13b3:
// guest 0x7f13b3
{
Step s(m,0x7f13b3,2);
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
// guest 0x7f13b5
{
Step s(m,0x7f13b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f13d4;
}
// guest 0x7f13b7
{
Step s(m,0x7f13b7,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f13ba
{
Step s(m,0x7f13ba,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f13bc
{
Step s(m,0x7f13bc,2);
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
// guest 0x7f13be
{
Step s(m,0x7f13be,3);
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
// guest 0x7f13c1
{
Step s(m,0x7f13c1,2);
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
// guest 0x7f13c3
{
Step s(m,0x7f13c3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f13d4;
}
// guest 0x7f13c5
{
Step s(m,0x7f13c5,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f13c8
{
Step s(m,0x7f13c8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13c9
{
Step s(m,0x7f13c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13ca
{
Step s(m,0x7f13ca,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f13ce
{
Step s(m,0x7f13ce,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f13cf
{
Step s(m,0x7f13cf,5);
return s.call(0x7f1370,0x80b670,0x7f13d4);
}
L7f13d4:
// guest 0x7f13d4
{
Step s(m,0x7f13d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f13d5
{
Step s(m,0x7f13d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f13d6
{
Step s(m,0x7f13d6,3);
return s.ret(8);
}
}
Transfer fn_7f2490(Machine& m,u32 pc){
switch(pc){
case 0x7f2490:goto L7f2490;
case 0x7f2498:goto L7f2498;
case 0x7f24a5:goto L7f24a5;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f2490:
// guest 0x7f2490
{
Step s(m,0x7f2490,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2491
{
Step s(m,0x7f2491,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f2493
{
Step s(m,0x7f2493,5);
return s.call(0x7f2490,0x7f1ff0,0x7f2498);
}
L7f2498:
// guest 0x7f2498
{
Step s(m,0x7f2498,5);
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
// guest 0x7f249d
{
Step s(m,0x7f249d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f24a8;
}
// guest 0x7f249f
{
Step s(m,0x7f249f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f24a0
{
Step s(m,0x7f24a0,5);
return s.call(0x7f2490,0x694fc6,0x7f24a5);
}
L7f24a5:
// guest 0x7f24a5
{
Step s(m,0x7f24a5,3);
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
L7f24a8:
// guest 0x7f24a8
{
Step s(m,0x7f24a8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f24aa
{
Step s(m,0x7f24aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f24ab
{
Step s(m,0x7f24ab,3);
return s.ret(4);
}
}
Transfer fn_7f24b0(Machine& m,u32 pc){
switch(pc){
case 0x7f24b0:goto L7f24b0;
case 0x7f24b8:goto L7f24b8;
case 0x7f24c5:goto L7f24c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f24b0:
// guest 0x7f24b0
{
Step s(m,0x7f24b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f24b1
{
Step s(m,0x7f24b1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f24b3
{
Step s(m,0x7f24b3,5);
return s.call(0x7f24b0,0x7f2320,0x7f24b8);
}
L7f24b8:
// guest 0x7f24b8
{
Step s(m,0x7f24b8,5);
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
// guest 0x7f24bd
{
Step s(m,0x7f24bd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f24c8;
}
// guest 0x7f24bf
{
Step s(m,0x7f24bf,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f24c0
{
Step s(m,0x7f24c0,5);
return s.call(0x7f24b0,0x694fc6,0x7f24c5);
}
L7f24c5:
// guest 0x7f24c5
{
Step s(m,0x7f24c5,3);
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
L7f24c8:
// guest 0x7f24c8
{
Step s(m,0x7f24c8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f24ca
{
Step s(m,0x7f24ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f24cb
{
Step s(m,0x7f24cb,3);
return s.ret(4);
}
}
Transfer fn_7f2c30(Machine& m,u32 pc){
switch(pc){
case 0x7f2c30:goto L7f2c30;
case 0x7f2c6e:goto L7f2c6e;
case 0x7f2c94:goto L7f2c94;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f2c30:
// guest 0x7f2c30
{
Step s(m,0x7f2c30,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f2c33
{
Step s(m,0x7f2c33,2);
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
// guest 0x7f2c35
{
Step s(m,0x7f2c35,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f2c3b;
}
// guest 0x7f2c37
{
Step s(m,0x7f2c37,2);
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
// guest 0x7f2c39
{
Step s(m,0x7f2c39,2);
s.retire();
goto L7f2c43;
}
L7f2c3b:
// guest 0x7f2c3b
{
Step s(m,0x7f2c3b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f2c3e
{
Step s(m,0x7f2c3e,2);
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
// guest 0x7f2c40
{
Step s(m,0x7f2c40,3);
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
L7f2c43:
// guest 0x7f2c43
{
Step s(m,0x7f2c43,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c44
{
Step s(m,0x7f2c44,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f2c48
{
Step s(m,0x7f2c48,2);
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
// guest 0x7f2c4a
{
Step s(m,0x7f2c4a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c4b
{
Step s(m,0x7f2c4b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f2c73;
}
// guest 0x7f2c4d
{
Step s(m,0x7f2c4d,2);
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
// guest 0x7f2c4f
{
Step s(m,0x7f2c4f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f2c55;
}
// guest 0x7f2c51
{
Step s(m,0x7f2c51,2);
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
// guest 0x7f2c53
{
Step s(m,0x7f2c53,2);
s.retire();
goto L7f2c5d;
}
L7f2c55:
// guest 0x7f2c55
{
Step s(m,0x7f2c55,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f2c58
{
Step s(m,0x7f2c58,2);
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
// guest 0x7f2c5a
{
Step s(m,0x7f2c5a,3);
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
L7f2c5d:
// guest 0x7f2c5d
{
Step s(m,0x7f2c5d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f2c60
{
Step s(m,0x7f2c60,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7f2c64
{
Step s(m,0x7f2c64,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c65
{
Step s(m,0x7f2c65,2);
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
// guest 0x7f2c67
{
Step s(m,0x7f2c67,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c68
{
Step s(m,0x7f2c68,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c69
{
Step s(m,0x7f2c69,5);
return s.call(0x7f2c30,0x7f27f0,0x7f2c6e);
}
L7f2c6e:
// guest 0x7f2c6e
{
Step s(m,0x7f2c6e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f2c6f
{
Step s(m,0x7f2c6f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f2c70
{
Step s(m,0x7f2c70,3);
return s.ret(8);
}
L7f2c73:
// guest 0x7f2c73
{
Step s(m,0x7f2c73,2);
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
// guest 0x7f2c75
{
Step s(m,0x7f2c75,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f2c94;
}
// guest 0x7f2c77
{
Step s(m,0x7f2c77,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f2c7a
{
Step s(m,0x7f2c7a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f2c7c
{
Step s(m,0x7f2c7c,2);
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
// guest 0x7f2c7e
{
Step s(m,0x7f2c7e,3);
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
// guest 0x7f2c81
{
Step s(m,0x7f2c81,2);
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
// guest 0x7f2c83
{
Step s(m,0x7f2c83,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f2c94;
}
// guest 0x7f2c85
{
Step s(m,0x7f2c85,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f2c88
{
Step s(m,0x7f2c88,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c89
{
Step s(m,0x7f2c89,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c8a
{
Step s(m,0x7f2c8a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f2c8e
{
Step s(m,0x7f2c8e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f2c8f
{
Step s(m,0x7f2c8f,5);
return s.call(0x7f2c30,0x80b670,0x7f2c94);
}
L7f2c94:
// guest 0x7f2c94
{
Step s(m,0x7f2c94,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f2c95
{
Step s(m,0x7f2c95,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f2c96
{
Step s(m,0x7f2c96,3);
return s.ret(8);
}
}
Transfer fn_7f38d0(Machine& m,u32 pc){
switch(pc){
case 0x7f38d0:goto L7f38d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f38d0:
// guest 0x7f38d0
{
Step s(m,0x7f38d0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f38d4
{
Step s(m,0x7f38d4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f38d6
{
Step s(m,0x7f38d6,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x15u,32);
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
// guest 0x7f38da
{
Step s(m,0x7f38da,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f38ea;
}
// guest 0x7f38dc
{
Step s(m,0x7f38dc,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L7f38e0:
// guest 0x7f38e0
{
Step s(m,0x7f38e0,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x7f38e2
{
Step s(m,0x7f38e2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f38e4
{
Step s(m,0x7f38e4,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x15u,32);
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
// guest 0x7f38e8
{
Step s(m,0x7f38e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f38e0;
}
L7f38ea:
// guest 0x7f38ea
{
Step s(m,0x7f38ea,1);
return s.ret(0);
}
}
Transfer fn_7f49b0(Machine& m,u32 pc){
switch(pc){
case 0x7f49b0:goto L7f49b0;
case 0x7f49b8:goto L7f49b8;
case 0x7f49c5:goto L7f49c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f49b0:
// guest 0x7f49b0
{
Step s(m,0x7f49b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f49b1
{
Step s(m,0x7f49b1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f49b3
{
Step s(m,0x7f49b3,5);
return s.call(0x7f49b0,0x7f3b00,0x7f49b8);
}
L7f49b8:
// guest 0x7f49b8
{
Step s(m,0x7f49b8,5);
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
// guest 0x7f49bd
{
Step s(m,0x7f49bd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f49c8;
}
// guest 0x7f49bf
{
Step s(m,0x7f49bf,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f49c0
{
Step s(m,0x7f49c0,5);
return s.call(0x7f49b0,0x694fc6,0x7f49c5);
}
L7f49c5:
// guest 0x7f49c5
{
Step s(m,0x7f49c5,3);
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
L7f49c8:
// guest 0x7f49c8
{
Step s(m,0x7f49c8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f49ca
{
Step s(m,0x7f49ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f49cb
{
Step s(m,0x7f49cb,3);
return s.ret(4);
}
}
Transfer fn_7f5170(Machine& m,u32 pc){
switch(pc){
case 0x7f5170:goto L7f5170;
case 0x7f5178:goto L7f5178;
case 0x7f5185:goto L7f5185;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f5170:
// guest 0x7f5170
{
Step s(m,0x7f5170,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5171
{
Step s(m,0x7f5171,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f5173
{
Step s(m,0x7f5173,5);
return s.call(0x7f5170,0x7f3ef0,0x7f5178);
}
L7f5178:
// guest 0x7f5178
{
Step s(m,0x7f5178,5);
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
// guest 0x7f517d
{
Step s(m,0x7f517d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f5188;
}
// guest 0x7f517f
{
Step s(m,0x7f517f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5180
{
Step s(m,0x7f5180,5);
return s.call(0x7f5170,0x694fc6,0x7f5185);
}
L7f5185:
// guest 0x7f5185
{
Step s(m,0x7f5185,3);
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
L7f5188:
// guest 0x7f5188
{
Step s(m,0x7f5188,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f518a
{
Step s(m,0x7f518a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f518b
{
Step s(m,0x7f518b,3);
return s.ret(4);
}
}
Transfer fn_7f52d0(Machine& m,u32 pc){
switch(pc){
case 0x7f52d0:goto L7f52d0;
case 0x7f532e:goto L7f532e;
case 0x7f5346:goto L7f5346;
case 0x7f5365:goto L7f5365;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f52d0:
// guest 0x7f52d0
{
Step s(m,0x7f52d0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f52d1
{
Step s(m,0x7f52d1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f52d2
{
Step s(m,0x7f52d2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f52d6
{
Step s(m,0x7f52d6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f52d7
{
Step s(m,0x7f52d7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f52d8
{
Step s(m,0x7f52d8,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f52da
{
Step s(m,0x7f52da,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f52dd
{
Step s(m,0x7f52dd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f52e0
{
Step s(m,0x7f52e0,4);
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
// guest 0x7f52e4
{
Step s(m,0x7f52e4,2);
s.put(4,1,0x1u);
s.retire();
}
// guest 0x7f52e6
{
Step s(m,0x7f52e6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f52ea
{
Step s(m,0x7f52ea,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f530d;
}
// guest 0x7f52ec
{
Step s(m,0x7f52ec,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f52ef
{
Step s(m,0x7f52ef,1);
s.retire();
}
L7f52f0:
// guest 0x7f52f0
{
Step s(m,0x7f52f0,3);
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
// guest 0x7f52f3
{
Step s(m,0x7f52f3,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f52f5
{
Step s(m,0x7f52f5,3);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
s.put(4,1,t0);
s.retire();
}
// guest 0x7f52f8
{
Step s(m,0x7f52f8,2);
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
// guest 0x7f52fa
{
Step s(m,0x7f52fa,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f52fe
{
Step s(m,0x7f52fe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f5304;
}
// guest 0x7f5300
{
Step s(m,0x7f5300,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f5302
{
Step s(m,0x7f5302,2);
s.retire();
goto L7f5307;
}
L7f5304:
// guest 0x7f5304
{
Step s(m,0x7f5304,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L7f5307:
// guest 0x7f5307
{
Step s(m,0x7f5307,4);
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
// guest 0x7f530b
{
Step s(m,0x7f530b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f52f0;
}
L7f530d:
// guest 0x7f530d
{
Step s(m,0x7f530d,2);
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
// guest 0x7f530f
{
Step s(m,0x7f530f,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x7f5311
{
Step s(m,0x7f5311,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5315
{
Step s(m,0x7f5315,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f534a;
}
// guest 0x7f5317
{
Step s(m,0x7f5317,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f531a
{
Step s(m,0x7f531a,2);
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
// guest 0x7f531c
{
Step s(m,0x7f531c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f5320
{
Step s(m,0x7f5320,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f5341;
}
// guest 0x7f5322
{
Step s(m,0x7f5322,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5323
{
Step s(m,0x7f5323,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5324
{
Step s(m,0x7f5324,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5326
{
Step s(m,0x7f5326,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5327
{
Step s(m,0x7f5327,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f5329
{
Step s(m,0x7f5329,5);
return s.call(0x7f52d0,0x7f3f60,0x7f532e);
}
L7f532e:
// guest 0x7f532e
{
Step s(m,0x7f532e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f5330
{
Step s(m,0x7f5330,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5334
{
Step s(m,0x7f5334,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f5335
{
Step s(m,0x7f5335,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f5336
{
Step s(m,0x7f5336,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f533a
{
Step s(m,0x7f533a,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f533c
{
Step s(m,0x7f533c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f533d
{
Step s(m,0x7f533d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f533e
{
Step s(m,0x7f533e,3);
return s.ret(8);
}
L7f5341:
// guest 0x7f5341
{
Step s(m,0x7f5341,5);
return s.call(0x7f52d0,0x6a3da0,0x7f5346);
}
L7f5346:
// guest 0x7f5346
{
Step s(m,0x7f5346,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L7f534a:
// guest 0x7f534a
{
Step s(m,0x7f534a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f534d
{
Step s(m,0x7f534d,3);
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
// guest 0x7f5350
{
Step s(m,0x7f5350,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f5378;
}
// guest 0x7f5352
{
Step s(m,0x7f5352,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5356
{
Step s(m,0x7f5356,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5357
{
Step s(m,0x7f5357,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5358
{
Step s(m,0x7f5358,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5359
{
Step s(m,0x7f5359,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f535d
{
Step s(m,0x7f535d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f535e
{
Step s(m,0x7f535e,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f5360
{
Step s(m,0x7f5360,5);
return s.call(0x7f52d0,0x7f3f60,0x7f5365);
}
L7f5365:
// guest 0x7f5365
{
Step s(m,0x7f5365,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f5367
{
Step s(m,0x7f5367,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f536b
{
Step s(m,0x7f536b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f536c
{
Step s(m,0x7f536c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f536d
{
Step s(m,0x7f536d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f536f
{
Step s(m,0x7f536f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f5373
{
Step s(m,0x7f5373,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f5374
{
Step s(m,0x7f5374,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5375
{
Step s(m,0x7f5375,3);
return s.ret(8);
}
L7f5378:
// guest 0x7f5378
{
Step s(m,0x7f5378,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f537c
{
Step s(m,0x7f537c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f537d
{
Step s(m,0x7f537d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f537e
{
Step s(m,0x7f537e,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f5382
{
Step s(m,0x7f5382,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5384
{
Step s(m,0x7f5384,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f5385
{
Step s(m,0x7f5385,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5386
{
Step s(m,0x7f5386,3);
return s.ret(8);
}
}
Transfer fn_7f5390(Machine& m,u32 pc){
switch(pc){
case 0x7f5390:goto L7f5390;
case 0x7f53ee:goto L7f53ee;
case 0x7f5406:goto L7f5406;
case 0x7f5425:goto L7f5425;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f5390:
// guest 0x7f5390
{
Step s(m,0x7f5390,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5391
{
Step s(m,0x7f5391,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5392
{
Step s(m,0x7f5392,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f5396
{
Step s(m,0x7f5396,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5397
{
Step s(m,0x7f5397,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5398
{
Step s(m,0x7f5398,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f539a
{
Step s(m,0x7f539a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f539d
{
Step s(m,0x7f539d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f53a0
{
Step s(m,0x7f53a0,4);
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
// guest 0x7f53a4
{
Step s(m,0x7f53a4,2);
s.put(4,1,0x1u);
s.retire();
}
// guest 0x7f53a6
{
Step s(m,0x7f53a6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f53aa
{
Step s(m,0x7f53aa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f53cd;
}
// guest 0x7f53ac
{
Step s(m,0x7f53ac,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f53af
{
Step s(m,0x7f53af,1);
s.retire();
}
L7f53b0:
// guest 0x7f53b0
{
Step s(m,0x7f53b0,3);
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
// guest 0x7f53b3
{
Step s(m,0x7f53b3,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f53b5
{
Step s(m,0x7f53b5,3);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
s.put(4,1,t0);
s.retire();
}
// guest 0x7f53b8
{
Step s(m,0x7f53b8,2);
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
// guest 0x7f53ba
{
Step s(m,0x7f53ba,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f53be
{
Step s(m,0x7f53be,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f53c4;
}
// guest 0x7f53c0
{
Step s(m,0x7f53c0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f53c2
{
Step s(m,0x7f53c2,2);
s.retire();
goto L7f53c7;
}
L7f53c4:
// guest 0x7f53c4
{
Step s(m,0x7f53c4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L7f53c7:
// guest 0x7f53c7
{
Step s(m,0x7f53c7,4);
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
// guest 0x7f53cb
{
Step s(m,0x7f53cb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f53b0;
}
L7f53cd:
// guest 0x7f53cd
{
Step s(m,0x7f53cd,2);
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
// guest 0x7f53cf
{
Step s(m,0x7f53cf,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x7f53d1
{
Step s(m,0x7f53d1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f53d5
{
Step s(m,0x7f53d5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f540a;
}
// guest 0x7f53d7
{
Step s(m,0x7f53d7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f53da
{
Step s(m,0x7f53da,2);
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
// guest 0x7f53dc
{
Step s(m,0x7f53dc,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f53e0
{
Step s(m,0x7f53e0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f5401;
}
// guest 0x7f53e2
{
Step s(m,0x7f53e2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f53e3
{
Step s(m,0x7f53e3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f53e4
{
Step s(m,0x7f53e4,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f53e6
{
Step s(m,0x7f53e6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f53e7
{
Step s(m,0x7f53e7,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f53e9
{
Step s(m,0x7f53e9,5);
return s.call(0x7f5390,0x7f4150,0x7f53ee);
}
L7f53ee:
// guest 0x7f53ee
{
Step s(m,0x7f53ee,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f53f0
{
Step s(m,0x7f53f0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f53f4
{
Step s(m,0x7f53f4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f53f5
{
Step s(m,0x7f53f5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f53f6
{
Step s(m,0x7f53f6,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f53fa
{
Step s(m,0x7f53fa,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f53fc
{
Step s(m,0x7f53fc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f53fd
{
Step s(m,0x7f53fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f53fe
{
Step s(m,0x7f53fe,3);
return s.ret(8);
}
L7f5401:
// guest 0x7f5401
{
Step s(m,0x7f5401,5);
return s.call(0x7f5390,0x6a3da0,0x7f5406);
}
L7f5406:
// guest 0x7f5406
{
Step s(m,0x7f5406,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L7f540a:
// guest 0x7f540a
{
Step s(m,0x7f540a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f540d
{
Step s(m,0x7f540d,3);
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
// guest 0x7f5410
{
Step s(m,0x7f5410,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f5438;
}
// guest 0x7f5412
{
Step s(m,0x7f5412,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5416
{
Step s(m,0x7f5416,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5417
{
Step s(m,0x7f5417,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5418
{
Step s(m,0x7f5418,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5419
{
Step s(m,0x7f5419,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f541d
{
Step s(m,0x7f541d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f541e
{
Step s(m,0x7f541e,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f5420
{
Step s(m,0x7f5420,5);
return s.call(0x7f5390,0x7f4150,0x7f5425);
}
L7f5425:
// guest 0x7f5425
{
Step s(m,0x7f5425,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f5427
{
Step s(m,0x7f5427,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f542b
{
Step s(m,0x7f542b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f542c
{
Step s(m,0x7f542c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f542d
{
Step s(m,0x7f542d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f542f
{
Step s(m,0x7f542f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f5433
{
Step s(m,0x7f5433,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f5434
{
Step s(m,0x7f5434,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5435
{
Step s(m,0x7f5435,3);
return s.ret(8);
}
L7f5438:
// guest 0x7f5438
{
Step s(m,0x7f5438,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f543c
{
Step s(m,0x7f543c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f543d
{
Step s(m,0x7f543d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f543e
{
Step s(m,0x7f543e,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f5442
{
Step s(m,0x7f5442,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5444
{
Step s(m,0x7f5444,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f5445
{
Step s(m,0x7f5445,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f5446
{
Step s(m,0x7f5446,3);
return s.ret(8);
}
}
Transfer fn_7f5450(Machine& m,u32 pc){
switch(pc){
case 0x7f5450:goto L7f5450;
case 0x7f5471:goto L7f5471;
case 0x7f54f4:goto L7f54f4;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f5450:
// guest 0x7f5450
{
Step s(m,0x7f5450,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5451
{
Step s(m,0x7f5451,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f5455
{
Step s(m,0x7f5455,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5456
{
Step s(m,0x7f5456,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f545a
{
Step s(m,0x7f545a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f545b
{
Step s(m,0x7f545b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f545d
{
Step s(m,0x7f545d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5460
{
Step s(m,0x7f5460,2);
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
// guest 0x7f5462
{
Step s(m,0x7f5462,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f549a;
}
// guest 0x7f5464
{
Step s(m,0x7f5464,2);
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
// guest 0x7f5466
{
Step s(m,0x7f5466,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f549a;
}
// guest 0x7f5468
{
Step s(m,0x7f5468,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f546b
{
Step s(m,0x7f546b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f546c
{
Step s(m,0x7f546c,5);
return s.call(0x7f5450,0x6ccec0,0x7f5471);
}
L7f5471:
// guest 0x7f5471
{
Step s(m,0x7f5471,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5474
{
Step s(m,0x7f5474,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5477
{
Step s(m,0x7f5477,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f547a
{
Step s(m,0x7f547a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5481
{
Step s(m,0x7f5481,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5483
{
Step s(m,0x7f5483,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5486
{
Step s(m,0x7f5486,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5489
{
Step s(m,0x7f5489,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f548c
{
Step s(m,0x7f548c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f548e
{
Step s(m,0x7f548e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5492
{
Step s(m,0x7f5492,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f5493
{
Step s(m,0x7f5493,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f5494
{
Step s(m,0x7f5494,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5496
{
Step s(m,0x7f5496,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f5497
{
Step s(m,0x7f5497,3);
return s.ret(12);
}
L7f549a:
// guest 0x7f549a
{
Step s(m,0x7f549a,2);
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
// guest 0x7f549c
{
Step s(m,0x7f549c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f54f8;
}
// guest 0x7f549e
{
Step s(m,0x7f549e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L7f54a0:
// guest 0x7f54a0
{
Step s(m,0x7f54a0,4);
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
// guest 0x7f54a4
{
Step s(m,0x7f54a4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f54a6
{
Step s(m,0x7f54a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54e7;
}
// guest 0x7f54a8
{
Step s(m,0x7f54a8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f54ab
{
Step s(m,0x7f54ab,4);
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
// guest 0x7f54af
{
Step s(m,0x7f54af,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54cc;
}
// guest 0x7f54b1
{
Step s(m,0x7f54b1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f54b3
{
Step s(m,0x7f54b3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f54b5
{
Step s(m,0x7f54b5,4);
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
// guest 0x7f54b9
{
Step s(m,0x7f54b9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54e7;
}
// guest 0x7f54bb
{
Step s(m,0x7f54bb,2);
s.retire();
goto L7f54c0;
}
L7f54c0:
// guest 0x7f54c0
{
Step s(m,0x7f54c0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f54c2
{
Step s(m,0x7f54c2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f54c4
{
Step s(m,0x7f54c4,4);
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
// guest 0x7f54c8
{
Step s(m,0x7f54c8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f54c0;
}
// guest 0x7f54ca
{
Step s(m,0x7f54ca,2);
s.retire();
goto L7f54e7;
}
L7f54cc:
// guest 0x7f54cc
{
Step s(m,0x7f54cc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f54cf
{
Step s(m,0x7f54cf,4);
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
// guest 0x7f54d3
{
Step s(m,0x7f54d3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54e5;
}
L7f54d5:
// guest 0x7f54d5
{
Step s(m,0x7f54d5,3);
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
// guest 0x7f54d8
{
Step s(m,0x7f54d8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54e5;
}
// guest 0x7f54da
{
Step s(m,0x7f54da,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f54dc
{
Step s(m,0x7f54dc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f54df
{
Step s(m,0x7f54df,4);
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
// guest 0x7f54e3
{
Step s(m,0x7f54e3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f54d5;
}
L7f54e5:
// guest 0x7f54e5
{
Step s(m,0x7f54e5,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L7f54e7:
// guest 0x7f54e7
{
Step s(m,0x7f54e7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f54e8
{
Step s(m,0x7f54e8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f54ec
{
Step s(m,0x7f54ec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f54ed
{
Step s(m,0x7f54ed,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f54ef
{
Step s(m,0x7f54ef,5);
return s.call(0x7f5450,0x7f43e0,0x7f54f4);
}
L7f54f4:
// guest 0x7f54f4
{
Step s(m,0x7f54f4,2);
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
// guest 0x7f54f6
{
Step s(m,0x7f54f6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f54a0;
}
L7f54f8:
// guest 0x7f54f8
{
Step s(m,0x7f54f8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f54fc
{
Step s(m,0x7f54fc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f54fd
{
Step s(m,0x7f54fd,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f54ff
{
Step s(m,0x7f54ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f5500
{
Step s(m,0x7f5500,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f5501
{
Step s(m,0x7f5501,3);
return s.ret(12);
}
}
Transfer fn_7f5510(Machine& m,u32 pc){
switch(pc){
case 0x7f5510:goto L7f5510;
case 0x7f5531:goto L7f5531;
case 0x7f55b4:goto L7f55b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f5510:
// guest 0x7f5510
{
Step s(m,0x7f5510,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5511
{
Step s(m,0x7f5511,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f5515
{
Step s(m,0x7f5515,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f5516
{
Step s(m,0x7f5516,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f551a
{
Step s(m,0x7f551a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f551b
{
Step s(m,0x7f551b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f551d
{
Step s(m,0x7f551d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5520
{
Step s(m,0x7f5520,2);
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
// guest 0x7f5522
{
Step s(m,0x7f5522,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f555a;
}
// guest 0x7f5524
{
Step s(m,0x7f5524,2);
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
// guest 0x7f5526
{
Step s(m,0x7f5526,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f555a;
}
// guest 0x7f5528
{
Step s(m,0x7f5528,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f552b
{
Step s(m,0x7f552b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f552c
{
Step s(m,0x7f552c,5);
return s.call(0x7f5510,0x6ccec0,0x7f5531);
}
L7f5531:
// guest 0x7f5531
{
Step s(m,0x7f5531,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5534
{
Step s(m,0x7f5534,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5537
{
Step s(m,0x7f5537,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f553a
{
Step s(m,0x7f553a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5541
{
Step s(m,0x7f5541,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5543
{
Step s(m,0x7f5543,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5546
{
Step s(m,0x7f5546,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f5549
{
Step s(m,0x7f5549,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f554c
{
Step s(m,0x7f554c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f554e
{
Step s(m,0x7f554e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f5552
{
Step s(m,0x7f5552,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f5553
{
Step s(m,0x7f5553,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f5554
{
Step s(m,0x7f5554,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f5556
{
Step s(m,0x7f5556,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f5557
{
Step s(m,0x7f5557,3);
return s.ret(12);
}
L7f555a:
// guest 0x7f555a
{
Step s(m,0x7f555a,2);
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
// guest 0x7f555c
{
Step s(m,0x7f555c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f55b8;
}
// guest 0x7f555e
{
Step s(m,0x7f555e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L7f5560:
// guest 0x7f5560
{
Step s(m,0x7f5560,4);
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
// guest 0x7f5564
{
Step s(m,0x7f5564,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f5566
{
Step s(m,0x7f5566,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f55a7;
}
// guest 0x7f5568
{
Step s(m,0x7f5568,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f556b
{
Step s(m,0x7f556b,4);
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
// guest 0x7f556f
{
Step s(m,0x7f556f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f558c;
}
// guest 0x7f5571
{
Step s(m,0x7f5571,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f5573
{
Step s(m,0x7f5573,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f5575
{
Step s(m,0x7f5575,4);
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
// guest 0x7f5579
{
Step s(m,0x7f5579,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f55a7;
}
// guest 0x7f557b
{
Step s(m,0x7f557b,2);
s.retire();
goto L7f5580;
}
L7f5580:
// guest 0x7f5580
{
Step s(m,0x7f5580,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f5582
{
Step s(m,0x7f5582,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f5584
{
Step s(m,0x7f5584,4);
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
// guest 0x7f5588
{
Step s(m,0x7f5588,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f5580;
}
// guest 0x7f558a
{
Step s(m,0x7f558a,2);
s.retire();
goto L7f55a7;
}
L7f558c:
// guest 0x7f558c
{
Step s(m,0x7f558c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f558f
{
Step s(m,0x7f558f,4);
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
// guest 0x7f5593
{
Step s(m,0x7f5593,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f55a5;
}
L7f5595:
// guest 0x7f5595
{
Step s(m,0x7f5595,3);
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
// guest 0x7f5598
{
Step s(m,0x7f5598,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f55a5;
}
// guest 0x7f559a
{
Step s(m,0x7f559a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7f559c
{
Step s(m,0x7f559c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f559f
{
Step s(m,0x7f559f,4);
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
// guest 0x7f55a3
{
Step s(m,0x7f55a3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f5595;
}
L7f55a5:
// guest 0x7f55a5
{
Step s(m,0x7f55a5,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L7f55a7:
// guest 0x7f55a7
{
Step s(m,0x7f55a7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f55a8
{
Step s(m,0x7f55a8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f55ac
{
Step s(m,0x7f55ac,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f55ad
{
Step s(m,0x7f55ad,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7f55af
{
Step s(m,0x7f55af,5);
return s.call(0x7f5510,0x7f4680,0x7f55b4);
}
L7f55b4:
// guest 0x7f55b4
{
Step s(m,0x7f55b4,2);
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
// guest 0x7f55b6
{
Step s(m,0x7f55b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f5560;
}
L7f55b8:
// guest 0x7f55b8
{
Step s(m,0x7f55b8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f55bc
{
Step s(m,0x7f55bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f55bd
{
Step s(m,0x7f55bd,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f55bf
{
Step s(m,0x7f55bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f55c0
{
Step s(m,0x7f55c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f55c1
{
Step s(m,0x7f55c1,3);
return s.ret(12);
}
}
Transfer fn_7f64a0(Machine& m,u32 pc){
switch(pc){
case 0x7f64a0:goto L7f64a0;
case 0x7f64ee:goto L7f64ee;
case 0x7f654e:goto L7f654e;
case 0x7f6564:goto L7f6564;
case 0x7f6572:goto L7f6572;
case 0x7f6583:goto L7f6583;
case 0x7f65a2:goto L7f65a2;
case 0x7f65e6:goto L7f65e6;
case 0x7f6600:goto L7f6600;
case 0x7f6618:goto L7f6618;
case 0x7f662e:goto L7f662e;
case 0x7f6639:goto L7f6639;
case 0x7f664b:goto L7f664b;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f64a0:
// guest 0x7f64a0
{
Step s(m,0x7f64a0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f64a4
{
Step s(m,0x7f64a4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f64a5
{
Step s(m,0x7f64a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f64a6
{
Step s(m,0x7f64a6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f64a8
{
Step s(m,0x7f64a8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f64aa
{
Step s(m,0x7f64aa,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f64ae
{
Step s(m,0x7f64ae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f64b1
{
Step s(m,0x7f64b1,2);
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
// guest 0x7f64b3
{
Step s(m,0x7f64b3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f64b4
{
Step s(m,0x7f64b4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f64ba;
}
// guest 0x7f64b6
{
Step s(m,0x7f64b6,2);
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
// guest 0x7f64b8
{
Step s(m,0x7f64b8,2);
s.retire();
goto L7f64c2;
}
L7f64ba:
// guest 0x7f64ba
{
Step s(m,0x7f64ba,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f64bd
{
Step s(m,0x7f64bd,2);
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
// guest 0x7f64bf
{
Step s(m,0x7f64bf,3);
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
L7f64c2:
// guest 0x7f64c2
{
Step s(m,0x7f64c2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f64c6
{
Step s(m,0x7f64c6,2);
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
// guest 0x7f64c8
{
Step s(m,0x7f64c8,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f664f;
}
// guest 0x7f64ce
{
Step s(m,0x7f64ce,2);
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
// guest 0x7f64d0
{
Step s(m,0x7f64d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f64d6;
}
// guest 0x7f64d2
{
Step s(m,0x7f64d2,2);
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
// guest 0x7f64d4
{
Step s(m,0x7f64d4,2);
s.retire();
goto L7f64de;
}
L7f64d6:
// guest 0x7f64d6
{
Step s(m,0x7f64d6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f64d9
{
Step s(m,0x7f64d9,2);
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
// guest 0x7f64db
{
Step s(m,0x7f64db,3);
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
L7f64de:
// guest 0x7f64de
{
Step s(m,0x7f64de,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x7f64e3
{
Step s(m,0x7f64e3,2);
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
// guest 0x7f64e5
{
Step s(m,0x7f64e5,2);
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
// guest 0x7f64e7
{
Step s(m,0x7f64e7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f64ee;
}
// guest 0x7f64e9
{
Step s(m,0x7f64e9,5);
return s.call(0x7f64a0,0x7f37b0,0x7f64ee);
}
L7f64ee:
// guest 0x7f64ee
{
Step s(m,0x7f64ee,2);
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
// guest 0x7f64f0
{
Step s(m,0x7f64f0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f64f6;
}
// guest 0x7f64f2
{
Step s(m,0x7f64f2,2);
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
// guest 0x7f64f4
{
Step s(m,0x7f64f4,2);
s.retire();
goto L7f64fe;
}
L7f64f6:
// guest 0x7f64f6
{
Step s(m,0x7f64f6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f64f9
{
Step s(m,0x7f64f9,2);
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
// guest 0x7f64fb
{
Step s(m,0x7f64fb,3);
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
L7f64fe:
// guest 0x7f64fe
{
Step s(m,0x7f64fe,2);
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
// guest 0x7f6500
{
Step s(m,0x7f6500,2);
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
// guest 0x7f6502
{
Step s(m,0x7f6502,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6503
{
Step s(m,0x7f6503,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f65bd;
}
// guest 0x7f6509
{
Step s(m,0x7f6509,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f650b
{
Step s(m,0x7f650b,2);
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
// guest 0x7f650d
{
Step s(m,0x7f650d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x7f6512
{
Step s(m,0x7f6512,2);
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
// guest 0x7f6514
{
Step s(m,0x7f6514,2);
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
// guest 0x7f6516
{
Step s(m,0x7f6516,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f651c;
}
// guest 0x7f6518
{
Step s(m,0x7f6518,2);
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
// guest 0x7f651a
{
Step s(m,0x7f651a,2);
s.retire();
goto L7f651e;
}
L7f651c:
// guest 0x7f651c
{
Step s(m,0x7f651c,2);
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
L7f651e:
// guest 0x7f651e
{
Step s(m,0x7f651e,2);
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
// guest 0x7f6520
{
Step s(m,0x7f6520,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f6526;
}
// guest 0x7f6522
{
Step s(m,0x7f6522,2);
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
// guest 0x7f6524
{
Step s(m,0x7f6524,2);
s.retire();
goto L7f652e;
}
L7f6526:
// guest 0x7f6526
{
Step s(m,0x7f6526,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6529
{
Step s(m,0x7f6529,2);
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
// guest 0x7f652b
{
Step s(m,0x7f652b,3);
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
L7f652e:
// guest 0x7f652e
{
Step s(m,0x7f652e,2);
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
// guest 0x7f6530
{
Step s(m,0x7f6530,2);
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
// guest 0x7f6532
{
Step s(m,0x7f6532,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f6546;
}
// guest 0x7f6534
{
Step s(m,0x7f6534,2);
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
// guest 0x7f6536
{
Step s(m,0x7f6536,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f653c;
}
// guest 0x7f6538
{
Step s(m,0x7f6538,2);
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
// guest 0x7f653a
{
Step s(m,0x7f653a,2);
s.retire();
goto L7f6544;
}
L7f653c:
// guest 0x7f653c
{
Step s(m,0x7f653c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f653f
{
Step s(m,0x7f653f,2);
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
// guest 0x7f6541
{
Step s(m,0x7f6541,3);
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
L7f6544:
// guest 0x7f6544
{
Step s(m,0x7f6544,2);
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
L7f6546:
// guest 0x7f6546
{
Step s(m,0x7f6546,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6548
{
Step s(m,0x7f6548,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6549
{
Step s(m,0x7f6549,5);
return s.call(0x7f64a0,0x7b2480,0x7f654e);
}
L7f654e:
// guest 0x7f654e
{
Step s(m,0x7f654e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6551
{
Step s(m,0x7f6551,3);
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
// guest 0x7f6554
{
Step s(m,0x7f6554,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x7f6556
{
Step s(m,0x7f6556,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f655a
{
Step s(m,0x7f655a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f655b
{
Step s(m,0x7f655b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f655c
{
Step s(m,0x7f655c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f655d
{
Step s(m,0x7f655d,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f655f
{
Step s(m,0x7f655f,5);
return s.call(0x7f64a0,0x7b2800,0x7f6564);
}
L7f6564:
// guest 0x7f6564
{
Step s(m,0x7f6564,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f6568
{
Step s(m,0x7f6568,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6569
{
Step s(m,0x7f6569,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f656a
{
Step s(m,0x7f656a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f656b
{
Step s(m,0x7f656b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f656d
{
Step s(m,0x7f656d,5);
return s.call(0x7f64a0,0x669e20,0x7f6572);
}
L7f6572:
// guest 0x7f6572
{
Step s(m,0x7f6572,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6576
{
Step s(m,0x7f6576,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6577
{
Step s(m,0x7f6577,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f657a
{
Step s(m,0x7f657a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f657b
{
Step s(m,0x7f657b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f657c
{
Step s(m,0x7f657c,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f657e
{
Step s(m,0x7f657e,5);
return s.call(0x7f64a0,0x7b2800,0x7f6583);
}
L7f6583:
// guest 0x7f6583
{
Step s(m,0x7f6583,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6586
{
Step s(m,0x7f6586,2);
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
// guest 0x7f6588
{
Step s(m,0x7f6588,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f658e;
}
// guest 0x7f658a
{
Step s(m,0x7f658a,2);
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
// guest 0x7f658c
{
Step s(m,0x7f658c,2);
s.retire();
goto L7f6596;
}
L7f658e:
// guest 0x7f658e
{
Step s(m,0x7f658e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6591
{
Step s(m,0x7f6591,2);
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
// guest 0x7f6593
{
Step s(m,0x7f6593,3);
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
L7f6596:
// guest 0x7f6596
{
Step s(m,0x7f6596,2);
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
// guest 0x7f6598
{
Step s(m,0x7f6598,2);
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
// guest 0x7f659a
{
Step s(m,0x7f659a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f65a5;
}
// guest 0x7f659c
{
Step s(m,0x7f659c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f659d
{
Step s(m,0x7f659d,5);
return s.call(0x7f64a0,0x694fc6,0x7f65a2);
}
L7f65a2:
// guest 0x7f65a2
{
Step s(m,0x7f65a2,3);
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
L7f65a5:
// guest 0x7f65a5
{
Step s(m,0x7f65a5,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f65a9
{
Step s(m,0x7f65a9,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f65ad
{
Step s(m,0x7f65ad,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f65b0
{
Step s(m,0x7f65b0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f65b1
{
Step s(m,0x7f65b1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f65b2
{
Step s(m,0x7f65b2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f65b5
{
Step s(m,0x7f65b5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f65b8
{
Step s(m,0x7f65b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f65b9
{
Step s(m,0x7f65b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f65ba
{
Step s(m,0x7f65ba,3);
return s.ret(12);
}
L7f65bd:
// guest 0x7f65bd
{
Step s(m,0x7f65bd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f65c0
{
Step s(m,0x7f65c0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f65c4
{
Step s(m,0x7f65c4,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x7f65c6
{
Step s(m,0x7f65c6,2);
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
// guest 0x7f65c8
{
Step s(m,0x7f65c8,3);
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
// guest 0x7f65cb
{
Step s(m,0x7f65cb,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f65d2
{
Step s(m,0x7f65d2,2);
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
// guest 0x7f65d4
{
Step s(m,0x7f65d4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f65d8
{
Step s(m,0x7f65d8,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f65da
{
Step s(m,0x7f65da,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f6622;
}
// guest 0x7f65dc
{
Step s(m,0x7f65dc,2);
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
// guest 0x7f65de
{
Step s(m,0x7f65de,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65df
{
Step s(m,0x7f65df,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65e0
{
Step s(m,0x7f65e0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65e1
{
Step s(m,0x7f65e1,5);
return s.call(0x7f64a0,0x7b2800,0x7f65e6);
}
L7f65e6:
// guest 0x7f65e6
{
Step s(m,0x7f65e6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f65e9
{
Step s(m,0x7f65e9,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x7f65eb
{
Step s(m,0x7f65eb,2);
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
// guest 0x7f65ed
{
Step s(m,0x7f65ed,3);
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
// guest 0x7f65f0
{
Step s(m,0x7f65f0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f65f4
{
Step s(m,0x7f65f4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65f5
{
Step s(m,0x7f65f5,2);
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
// guest 0x7f65f7
{
Step s(m,0x7f65f7,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65f8
{
Step s(m,0x7f65f8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f65f9
{
Step s(m,0x7f65f9,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f65fb
{
Step s(m,0x7f65fb,5);
return s.call(0x7f64a0,0x669e20,0x7f6600);
}
L7f6600:
// guest 0x7f6600
{
Step s(m,0x7f6600,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6604
{
Step s(m,0x7f6604,3);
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
// guest 0x7f6607
{
Step s(m,0x7f6607,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f660a
{
Step s(m,0x7f660a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f660e
{
Step s(m,0x7f660e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f660f
{
Step s(m,0x7f660f,2);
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
// guest 0x7f6611
{
Step s(m,0x7f6611,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6612
{
Step s(m,0x7f6612,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6613
{
Step s(m,0x7f6613,5);
return s.call(0x7f64a0,0x4b3770,0x7f6618);
}
L7f6618:
// guest 0x7f6618
{
Step s(m,0x7f6618,3);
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
// guest 0x7f661b
{
Step s(m,0x7f661b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f661c
{
Step s(m,0x7f661c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f661d
{
Step s(m,0x7f661d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f661e
{
Step s(m,0x7f661e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f661f
{
Step s(m,0x7f661f,3);
return s.ret(12);
}
L7f6622:
// guest 0x7f6622
{
Step s(m,0x7f6622,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6623
{
Step s(m,0x7f6623,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x7f6625
{
Step s(m,0x7f6625,2);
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
// guest 0x7f6627
{
Step s(m,0x7f6627,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6628
{
Step s(m,0x7f6628,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6629
{
Step s(m,0x7f6629,5);
return s.call(0x7f64a0,0x7b2800,0x7f662e);
}
L7f662e:
// guest 0x7f662e
{
Step s(m,0x7f662e,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f662f
{
Step s(m,0x7f662f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6630
{
Step s(m,0x7f6630,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6631
{
Step s(m,0x7f6631,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6634
{
Step s(m,0x7f6634,5);
return s.call(0x7f64a0,0x50aaa0,0x7f6639);
}
L7f6639:
// guest 0x7f6639
{
Step s(m,0x7f6639,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f663d
{
Step s(m,0x7f663d,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f6641
{
Step s(m,0x7f6641,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6642
{
Step s(m,0x7f6642,2);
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
// guest 0x7f6644
{
Step s(m,0x7f6644,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6645
{
Step s(m,0x7f6645,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6646
{
Step s(m,0x7f6646,5);
return s.call(0x7f64a0,0x4b3770,0x7f664b);
}
L7f664b:
// guest 0x7f664b
{
Step s(m,0x7f664b,3);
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
// guest 0x7f664e
{
Step s(m,0x7f664e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L7f664f:
// guest 0x7f664f
{
Step s(m,0x7f664f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f6650
{
Step s(m,0x7f6650,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f6651
{
Step s(m,0x7f6651,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f6652
{
Step s(m,0x7f6652,3);
return s.ret(12);
}
}
Transfer fn_7f6660(Machine& m,u32 pc){
switch(pc){
case 0x7f6660:goto L7f6660;
case 0x7f66ae:goto L7f66ae;
case 0x7f670e:goto L7f670e;
case 0x7f6724:goto L7f6724;
case 0x7f6732:goto L7f6732;
case 0x7f6743:goto L7f6743;
case 0x7f6762:goto L7f6762;
case 0x7f67a6:goto L7f67a6;
case 0x7f67c0:goto L7f67c0;
case 0x7f67d8:goto L7f67d8;
case 0x7f67ee:goto L7f67ee;
case 0x7f67f9:goto L7f67f9;
case 0x7f680b:goto L7f680b;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f6660:
// guest 0x7f6660
{
Step s(m,0x7f6660,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6664
{
Step s(m,0x7f6664,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6665
{
Step s(m,0x7f6665,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6666
{
Step s(m,0x7f6666,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f6668
{
Step s(m,0x7f6668,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f666a
{
Step s(m,0x7f666a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f666e
{
Step s(m,0x7f666e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6671
{
Step s(m,0x7f6671,2);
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
// guest 0x7f6673
{
Step s(m,0x7f6673,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6674
{
Step s(m,0x7f6674,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f667a;
}
// guest 0x7f6676
{
Step s(m,0x7f6676,2);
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
// guest 0x7f6678
{
Step s(m,0x7f6678,2);
s.retire();
goto L7f6682;
}
L7f667a:
// guest 0x7f667a
{
Step s(m,0x7f667a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f667d
{
Step s(m,0x7f667d,2);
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
// guest 0x7f667f
{
Step s(m,0x7f667f,3);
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
L7f6682:
// guest 0x7f6682
{
Step s(m,0x7f6682,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f6686
{
Step s(m,0x7f6686,2);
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
// guest 0x7f6688
{
Step s(m,0x7f6688,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f680f;
}
// guest 0x7f668e
{
Step s(m,0x7f668e,2);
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
// guest 0x7f6690
{
Step s(m,0x7f6690,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f6696;
}
// guest 0x7f6692
{
Step s(m,0x7f6692,2);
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
// guest 0x7f6694
{
Step s(m,0x7f6694,2);
s.retire();
goto L7f669e;
}
L7f6696:
// guest 0x7f6696
{
Step s(m,0x7f6696,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6699
{
Step s(m,0x7f6699,2);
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
// guest 0x7f669b
{
Step s(m,0x7f669b,3);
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
L7f669e:
// guest 0x7f669e
{
Step s(m,0x7f669e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x7f66a3
{
Step s(m,0x7f66a3,2);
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
// guest 0x7f66a5
{
Step s(m,0x7f66a5,2);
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
// guest 0x7f66a7
{
Step s(m,0x7f66a7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f66ae;
}
// guest 0x7f66a9
{
Step s(m,0x7f66a9,5);
return s.call(0x7f6660,0x7f3870,0x7f66ae);
}
L7f66ae:
// guest 0x7f66ae
{
Step s(m,0x7f66ae,2);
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
// guest 0x7f66b0
{
Step s(m,0x7f66b0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f66b6;
}
// guest 0x7f66b2
{
Step s(m,0x7f66b2,2);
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
// guest 0x7f66b4
{
Step s(m,0x7f66b4,2);
s.retire();
goto L7f66be;
}
L7f66b6:
// guest 0x7f66b6
{
Step s(m,0x7f66b6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f66b9
{
Step s(m,0x7f66b9,2);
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
// guest 0x7f66bb
{
Step s(m,0x7f66bb,3);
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
L7f66be:
// guest 0x7f66be
{
Step s(m,0x7f66be,2);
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
// guest 0x7f66c0
{
Step s(m,0x7f66c0,2);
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
// guest 0x7f66c2
{
Step s(m,0x7f66c2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f66c3
{
Step s(m,0x7f66c3,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f677d;
}
// guest 0x7f66c9
{
Step s(m,0x7f66c9,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f66cb
{
Step s(m,0x7f66cb,2);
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
// guest 0x7f66cd
{
Step s(m,0x7f66cd,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x7f66d2
{
Step s(m,0x7f66d2,2);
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
// guest 0x7f66d4
{
Step s(m,0x7f66d4,2);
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
// guest 0x7f66d6
{
Step s(m,0x7f66d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f66dc;
}
// guest 0x7f66d8
{
Step s(m,0x7f66d8,2);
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
// guest 0x7f66da
{
Step s(m,0x7f66da,2);
s.retire();
goto L7f66de;
}
L7f66dc:
// guest 0x7f66dc
{
Step s(m,0x7f66dc,2);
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
L7f66de:
// guest 0x7f66de
{
Step s(m,0x7f66de,2);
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
// guest 0x7f66e0
{
Step s(m,0x7f66e0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f66e6;
}
// guest 0x7f66e2
{
Step s(m,0x7f66e2,2);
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
// guest 0x7f66e4
{
Step s(m,0x7f66e4,2);
s.retire();
goto L7f66ee;
}
L7f66e6:
// guest 0x7f66e6
{
Step s(m,0x7f66e6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f66e9
{
Step s(m,0x7f66e9,2);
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
// guest 0x7f66eb
{
Step s(m,0x7f66eb,3);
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
L7f66ee:
// guest 0x7f66ee
{
Step s(m,0x7f66ee,2);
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
// guest 0x7f66f0
{
Step s(m,0x7f66f0,2);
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
// guest 0x7f66f2
{
Step s(m,0x7f66f2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f6706;
}
// guest 0x7f66f4
{
Step s(m,0x7f66f4,2);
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
// guest 0x7f66f6
{
Step s(m,0x7f66f6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f66fc;
}
// guest 0x7f66f8
{
Step s(m,0x7f66f8,2);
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
// guest 0x7f66fa
{
Step s(m,0x7f66fa,2);
s.retire();
goto L7f6704;
}
L7f66fc:
// guest 0x7f66fc
{
Step s(m,0x7f66fc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f66ff
{
Step s(m,0x7f66ff,2);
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
// guest 0x7f6701
{
Step s(m,0x7f6701,3);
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
L7f6704:
// guest 0x7f6704
{
Step s(m,0x7f6704,2);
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
L7f6706:
// guest 0x7f6706
{
Step s(m,0x7f6706,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6708
{
Step s(m,0x7f6708,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6709
{
Step s(m,0x7f6709,5);
return s.call(0x7f6660,0x7b2480,0x7f670e);
}
L7f670e:
// guest 0x7f670e
{
Step s(m,0x7f670e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6711
{
Step s(m,0x7f6711,3);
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
// guest 0x7f6714
{
Step s(m,0x7f6714,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x7f6716
{
Step s(m,0x7f6716,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f671a
{
Step s(m,0x7f671a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f671b
{
Step s(m,0x7f671b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f671c
{
Step s(m,0x7f671c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f671d
{
Step s(m,0x7f671d,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f671f
{
Step s(m,0x7f671f,5);
return s.call(0x7f6660,0x7b2800,0x7f6724);
}
L7f6724:
// guest 0x7f6724
{
Step s(m,0x7f6724,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f6728
{
Step s(m,0x7f6728,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6729
{
Step s(m,0x7f6729,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f672a
{
Step s(m,0x7f672a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f672b
{
Step s(m,0x7f672b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f672d
{
Step s(m,0x7f672d,5);
return s.call(0x7f6660,0x669e20,0x7f6732);
}
L7f6732:
// guest 0x7f6732
{
Step s(m,0x7f6732,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6736
{
Step s(m,0x7f6736,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6737
{
Step s(m,0x7f6737,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f673a
{
Step s(m,0x7f673a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f673b
{
Step s(m,0x7f673b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f673c
{
Step s(m,0x7f673c,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f673e
{
Step s(m,0x7f673e,5);
return s.call(0x7f6660,0x7b2800,0x7f6743);
}
L7f6743:
// guest 0x7f6743
{
Step s(m,0x7f6743,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6746
{
Step s(m,0x7f6746,2);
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
// guest 0x7f6748
{
Step s(m,0x7f6748,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f674e;
}
// guest 0x7f674a
{
Step s(m,0x7f674a,2);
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
// guest 0x7f674c
{
Step s(m,0x7f674c,2);
s.retire();
goto L7f6756;
}
L7f674e:
// guest 0x7f674e
{
Step s(m,0x7f674e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6751
{
Step s(m,0x7f6751,2);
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
// guest 0x7f6753
{
Step s(m,0x7f6753,3);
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
L7f6756:
// guest 0x7f6756
{
Step s(m,0x7f6756,2);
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
// guest 0x7f6758
{
Step s(m,0x7f6758,2);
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
// guest 0x7f675a
{
Step s(m,0x7f675a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f6765;
}
// guest 0x7f675c
{
Step s(m,0x7f675c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f675d
{
Step s(m,0x7f675d,5);
return s.call(0x7f6660,0x694fc6,0x7f6762);
}
L7f6762:
// guest 0x7f6762
{
Step s(m,0x7f6762,3);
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
L7f6765:
// guest 0x7f6765
{
Step s(m,0x7f6765,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f6769
{
Step s(m,0x7f6769,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f676d
{
Step s(m,0x7f676d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6770
{
Step s(m,0x7f6770,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f6771
{
Step s(m,0x7f6771,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f6772
{
Step s(m,0x7f6772,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6775
{
Step s(m,0x7f6775,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6778
{
Step s(m,0x7f6778,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f6779
{
Step s(m,0x7f6779,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f677a
{
Step s(m,0x7f677a,3);
return s.ret(12);
}
L7f677d:
// guest 0x7f677d
{
Step s(m,0x7f677d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f6780
{
Step s(m,0x7f6780,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f6784
{
Step s(m,0x7f6784,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x7f6786
{
Step s(m,0x7f6786,2);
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
// guest 0x7f6788
{
Step s(m,0x7f6788,3);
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
// guest 0x7f678b
{
Step s(m,0x7f678b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6792
{
Step s(m,0x7f6792,2);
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
// guest 0x7f6794
{
Step s(m,0x7f6794,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6798
{
Step s(m,0x7f6798,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f679a
{
Step s(m,0x7f679a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f67e2;
}
// guest 0x7f679c
{
Step s(m,0x7f679c,2);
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
// guest 0x7f679e
{
Step s(m,0x7f679e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f679f
{
Step s(m,0x7f679f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67a0
{
Step s(m,0x7f67a0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67a1
{
Step s(m,0x7f67a1,5);
return s.call(0x7f6660,0x7b2800,0x7f67a6);
}
L7f67a6:
// guest 0x7f67a6
{
Step s(m,0x7f67a6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f67a9
{
Step s(m,0x7f67a9,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x7f67ab
{
Step s(m,0x7f67ab,2);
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
// guest 0x7f67ad
{
Step s(m,0x7f67ad,3);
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
// guest 0x7f67b0
{
Step s(m,0x7f67b0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f67b4
{
Step s(m,0x7f67b4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67b5
{
Step s(m,0x7f67b5,2);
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
// guest 0x7f67b7
{
Step s(m,0x7f67b7,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67b8
{
Step s(m,0x7f67b8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67b9
{
Step s(m,0x7f67b9,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f67bb
{
Step s(m,0x7f67bb,5);
return s.call(0x7f6660,0x669e20,0x7f67c0);
}
L7f67c0:
// guest 0x7f67c0
{
Step s(m,0x7f67c0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f67c4
{
Step s(m,0x7f67c4,3);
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
// guest 0x7f67c7
{
Step s(m,0x7f67c7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f67ca
{
Step s(m,0x7f67ca,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f67ce
{
Step s(m,0x7f67ce,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67cf
{
Step s(m,0x7f67cf,2);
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
// guest 0x7f67d1
{
Step s(m,0x7f67d1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67d2
{
Step s(m,0x7f67d2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67d3
{
Step s(m,0x7f67d3,5);
return s.call(0x7f6660,0x4b3770,0x7f67d8);
}
L7f67d8:
// guest 0x7f67d8
{
Step s(m,0x7f67d8,3);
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
// guest 0x7f67db
{
Step s(m,0x7f67db,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f67dc
{
Step s(m,0x7f67dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f67dd
{
Step s(m,0x7f67dd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f67de
{
Step s(m,0x7f67de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f67df
{
Step s(m,0x7f67df,3);
return s.ret(12);
}
L7f67e2:
// guest 0x7f67e2
{
Step s(m,0x7f67e2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67e3
{
Step s(m,0x7f67e3,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x7f67e5
{
Step s(m,0x7f67e5,2);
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
// guest 0x7f67e7
{
Step s(m,0x7f67e7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67e8
{
Step s(m,0x7f67e8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67e9
{
Step s(m,0x7f67e9,5);
return s.call(0x7f6660,0x7b2800,0x7f67ee);
}
L7f67ee:
// guest 0x7f67ee
{
Step s(m,0x7f67ee,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67ef
{
Step s(m,0x7f67ef,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67f0
{
Step s(m,0x7f67f0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f67f1
{
Step s(m,0x7f67f1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f67f4
{
Step s(m,0x7f67f4,5);
return s.call(0x7f6660,0x50aaa0,0x7f67f9);
}
L7f67f9:
// guest 0x7f67f9
{
Step s(m,0x7f67f9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f67fd
{
Step s(m,0x7f67fd,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f6801
{
Step s(m,0x7f6801,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6802
{
Step s(m,0x7f6802,2);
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
// guest 0x7f6804
{
Step s(m,0x7f6804,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6805
{
Step s(m,0x7f6805,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6806
{
Step s(m,0x7f6806,5);
return s.call(0x7f6660,0x4b3770,0x7f680b);
}
L7f680b:
// guest 0x7f680b
{
Step s(m,0x7f680b,3);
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
// guest 0x7f680e
{
Step s(m,0x7f680e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L7f680f:
// guest 0x7f680f
{
Step s(m,0x7f680f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f6810
{
Step s(m,0x7f6810,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f6811
{
Step s(m,0x7f6811,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f6812
{
Step s(m,0x7f6812,3);
return s.ret(12);
}
}
Transfer fn_7f6f30(Machine& m,u32 pc){
switch(pc){
case 0x7f6f30:goto L7f6f30;
case 0x7f6f47:goto L7f6f47;
case 0x7f6f50:goto L7f6f50;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f6f30:
// guest 0x7f6f30
{
Step s(m,0x7f6f30,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f31
{
Step s(m,0x7f6f31,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f32
{
Step s(m,0x7f6f32,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f6f34
{
Step s(m,0x7f6f34,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6f37
{
Step s(m,0x7f6f37,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f6f39
{
Step s(m,0x7f6f39,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f3a
{
Step s(m,0x7f6f3a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f3b
{
Step s(m,0x7f6f3b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f6f3f
{
Step s(m,0x7f6f3f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f40
{
Step s(m,0x7f6f40,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f6f42
{
Step s(m,0x7f6f42,5);
return s.call(0x7f6f30,0x7f5450,0x7f6f47);
}
L7f6f47:
// guest 0x7f6f47
{
Step s(m,0x7f6f47,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6f4a
{
Step s(m,0x7f6f4a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f4b
{
Step s(m,0x7f6f4b,5);
return s.call(0x7f6f30,0x694fc6,0x7f6f50);
}
L7f6f50:
// guest 0x7f6f50
{
Step s(m,0x7f6f50,3);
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
// guest 0x7f6f53
{
Step s(m,0x7f6f53,2);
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
// guest 0x7f6f55
{
Step s(m,0x7f6f55,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6f58
{
Step s(m,0x7f6f58,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6f5b
{
Step s(m,0x7f6f5b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f6f5c
{
Step s(m,0x7f6f5c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6f5d
{
Step s(m,0x7f6f5d,1);
return s.ret(0);
}
}
Transfer fn_7f6f60(Machine& m,u32 pc){
switch(pc){
case 0x7f6f60:goto L7f6f60;
case 0x7f6f77:goto L7f6f77;
case 0x7f6f80:goto L7f6f80;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f6f60:
// guest 0x7f6f60
{
Step s(m,0x7f6f60,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f61
{
Step s(m,0x7f6f61,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f62
{
Step s(m,0x7f6f62,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f6f64
{
Step s(m,0x7f6f64,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f6f67
{
Step s(m,0x7f6f67,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f6f69
{
Step s(m,0x7f6f69,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f6a
{
Step s(m,0x7f6f6a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f6b
{
Step s(m,0x7f6f6b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f6f6f
{
Step s(m,0x7f6f6f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f70
{
Step s(m,0x7f6f70,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f6f72
{
Step s(m,0x7f6f72,5);
return s.call(0x7f6f60,0x7f5510,0x7f6f77);
}
L7f6f77:
// guest 0x7f6f77
{
Step s(m,0x7f6f77,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6f7a
{
Step s(m,0x7f6f7a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f6f7b
{
Step s(m,0x7f6f7b,5);
return s.call(0x7f6f60,0x694fc6,0x7f6f80);
}
L7f6f80:
// guest 0x7f6f80
{
Step s(m,0x7f6f80,3);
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
// guest 0x7f6f83
{
Step s(m,0x7f6f83,2);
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
// guest 0x7f6f85
{
Step s(m,0x7f6f85,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6f88
{
Step s(m,0x7f6f88,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f6f8b
{
Step s(m,0x7f6f8b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f6f8c
{
Step s(m,0x7f6f8c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f6f8d
{
Step s(m,0x7f6f8d,1);
return s.ret(0);
}
}
Transfer fn_7f7100(Machine& m,u32 pc){
switch(pc){
case 0x7f7100:goto L7f7100;
case 0x7f7109:goto L7f7109;
case 0x7f7118:goto L7f7118;
case 0x7f7131:goto L7f7131;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7100:
// guest 0x7f7100
{
Step s(m,0x7f7100,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7101
{
Step s(m,0x7f7101,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7102
{
Step s(m,0x7f7102,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7104
{
Step s(m,0x7f7104,5);
return s.call(0x7f7100,0x666e30,0x7f7109);
}
L7f7109:
// guest 0x7f7109
{
Step s(m,0x7f7109,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f710c
{
Step s(m,0x7f710c,2);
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
// guest 0x7f710e
{
Step s(m,0x7f710e,2);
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
// guest 0x7f7110
{
Step s(m,0x7f7110,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f711b;
}
// guest 0x7f7112
{
Step s(m,0x7f7112,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7113
{
Step s(m,0x7f7113,5);
return s.call(0x7f7100,0x694fc6,0x7f7118);
}
L7f7118:
// guest 0x7f7118
{
Step s(m,0x7f7118,3);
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
L7f711b:
// guest 0x7f711b
{
Step s(m,0x7f711b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f711e
{
Step s(m,0x7f711e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7121
{
Step s(m,0x7f7121,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7124
{
Step s(m,0x7f7124,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7127
{
Step s(m,0x7f7127,2);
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
// guest 0x7f7129
{
Step s(m,0x7f7129,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7134;
}
// guest 0x7f712b
{
Step s(m,0x7f712b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f712c
{
Step s(m,0x7f712c,5);
return s.call(0x7f7100,0x694fc6,0x7f7131);
}
L7f7131:
// guest 0x7f7131
{
Step s(m,0x7f7131,3);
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
L7f7134:
// guest 0x7f7134
{
Step s(m,0x7f7134,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7137
{
Step s(m,0x7f7137,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f713a
{
Step s(m,0x7f713a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f713d
{
Step s(m,0x7f713d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f713e
{
Step s(m,0x7f713e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f713f
{
Step s(m,0x7f713f,1);
return s.ret(0);
}
}
Transfer fn_7f71c0(Machine& m,u32 pc){
switch(pc){
case 0x7f71c0:goto L7f71c0;
case 0x7f71fe:goto L7f71fe;
case 0x7f7224:goto L7f7224;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f71c0:
// guest 0x7f71c0
{
Step s(m,0x7f71c0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f71c3
{
Step s(m,0x7f71c3,2);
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
// guest 0x7f71c5
{
Step s(m,0x7f71c5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f71cb;
}
// guest 0x7f71c7
{
Step s(m,0x7f71c7,2);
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
// guest 0x7f71c9
{
Step s(m,0x7f71c9,2);
s.retire();
goto L7f71d3;
}
L7f71cb:
// guest 0x7f71cb
{
Step s(m,0x7f71cb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f71ce
{
Step s(m,0x7f71ce,2);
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
// guest 0x7f71d0
{
Step s(m,0x7f71d0,3);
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
L7f71d3:
// guest 0x7f71d3
{
Step s(m,0x7f71d3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f71d4
{
Step s(m,0x7f71d4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f71d8
{
Step s(m,0x7f71d8,2);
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
// guest 0x7f71da
{
Step s(m,0x7f71da,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f71db
{
Step s(m,0x7f71db,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7203;
}
// guest 0x7f71dd
{
Step s(m,0x7f71dd,2);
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
// guest 0x7f71df
{
Step s(m,0x7f71df,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f71e5;
}
// guest 0x7f71e1
{
Step s(m,0x7f71e1,2);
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
// guest 0x7f71e3
{
Step s(m,0x7f71e3,2);
s.retire();
goto L7f71ed;
}
L7f71e5:
// guest 0x7f71e5
{
Step s(m,0x7f71e5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f71e8
{
Step s(m,0x7f71e8,2);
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
// guest 0x7f71ea
{
Step s(m,0x7f71ea,3);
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
L7f71ed:
// guest 0x7f71ed
{
Step s(m,0x7f71ed,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f71f0
{
Step s(m,0x7f71f0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7f71f4
{
Step s(m,0x7f71f4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f71f5
{
Step s(m,0x7f71f5,2);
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
// guest 0x7f71f7
{
Step s(m,0x7f71f7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f71f8
{
Step s(m,0x7f71f8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f71f9
{
Step s(m,0x7f71f9,5);
return s.call(0x7f71c0,0x7f6820,0x7f71fe);
}
L7f71fe:
// guest 0x7f71fe
{
Step s(m,0x7f71fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f71ff
{
Step s(m,0x7f71ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7200
{
Step s(m,0x7f7200,3);
return s.ret(8);
}
L7f7203:
// guest 0x7f7203
{
Step s(m,0x7f7203,2);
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
// guest 0x7f7205
{
Step s(m,0x7f7205,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7224;
}
// guest 0x7f7207
{
Step s(m,0x7f7207,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f720a
{
Step s(m,0x7f720a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f720c
{
Step s(m,0x7f720c,2);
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
// guest 0x7f720e
{
Step s(m,0x7f720e,3);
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
// guest 0x7f7211
{
Step s(m,0x7f7211,2);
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
// guest 0x7f7213
{
Step s(m,0x7f7213,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7224;
}
// guest 0x7f7215
{
Step s(m,0x7f7215,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7218
{
Step s(m,0x7f7218,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7219
{
Step s(m,0x7f7219,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f721a
{
Step s(m,0x7f721a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f721e
{
Step s(m,0x7f721e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f721f
{
Step s(m,0x7f721f,5);
return s.call(0x7f71c0,0x80b670,0x7f7224);
}
L7f7224:
// guest 0x7f7224
{
Step s(m,0x7f7224,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7225
{
Step s(m,0x7f7225,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7226
{
Step s(m,0x7f7226,3);
return s.ret(8);
}
}
Transfer fn_7f78e0(Machine& m,u32 pc){
switch(pc){
case 0x7f78e0:goto L7f78e0;
case 0x7f7928:goto L7f7928;
case 0x7f7949:goto L7f7949;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f78e0:
// guest 0x7f78e0
{
Step s(m,0x7f78e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f78e1
{
Step s(m,0x7f78e1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f78e2
{
Step s(m,0x7f78e2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f78e4
{
Step s(m,0x7f78e4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f78e7
{
Step s(m,0x7f78e7,2);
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
// guest 0x7f78e9
{
Step s(m,0x7f78e9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f78ef;
}
// guest 0x7f78eb
{
Step s(m,0x7f78eb,2);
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
// guest 0x7f78ed
{
Step s(m,0x7f78ed,2);
s.retire();
goto L7f78f7;
}
L7f78ef:
// guest 0x7f78ef
{
Step s(m,0x7f78ef,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f78f2
{
Step s(m,0x7f78f2,2);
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
// guest 0x7f78f4
{
Step s(m,0x7f78f4,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
L7f78f7:
// guest 0x7f78f7
{
Step s(m,0x7f78f7,2);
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
// guest 0x7f78f9
{
Step s(m,0x7f78f9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7937;
}
// guest 0x7f78fb
{
Step s(m,0x7f78fb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f78fe
{
Step s(m,0x7f78fe,2);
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
// guest 0x7f7900
{
Step s(m,0x7f7900,3);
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
// guest 0x7f7903
{
Step s(m,0x7f7903,2);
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
// guest 0x7f7905
{
Step s(m,0x7f7905,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7937;
}
// guest 0x7f7907
{
Step s(m,0x7f7907,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f790b
{
Step s(m,0x7f790b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f790f
{
Step s(m,0x7f790f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7910
{
Step s(m,0x7f7910,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7913
{
Step s(m,0x7f7913,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f7918
{
Step s(m,0x7f7918,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f791c
{
Step s(m,0x7f791c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f791d
{
Step s(m,0x7f791d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f791e
{
Step s(m,0x7f791e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f791f
{
Step s(m,0x7f791f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7920
{
Step s(m,0x7f7920,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7922
{
Step s(m,0x7f7922,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7923
{
Step s(m,0x7f7923,5);
return s.call(0x7f78e0,0x7c2d70,0x7f7928);
}
L7f7928:
// guest 0x7f7928
{
Step s(m,0x7f7928,3);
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
// guest 0x7f792b
{
Step s(m,0x7f792b,3);
s.set_flag(512,carry(s.reg(28,4),0x8u,32));
s.set_flag(516,((s.reg(28,4)^0x8u^(s.reg(28,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x8u,32));
s.put(28,4,add(s.reg(28,4),0x8u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7f792e
{
Step s(m,0x7f792e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7931
{
Step s(m,0x7f7931,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7932
{
Step s(m,0x7f7932,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7933
{
Step s(m,0x7f7933,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7934
{
Step s(m,0x7f7934,3);
return s.ret(4);
}
L7f7937:
// guest 0x7f7937
{
Step s(m,0x7f7937,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f793b
{
Step s(m,0x7f793b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f793e
{
Step s(m,0x7f793e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f793f
{
Step s(m,0x7f793f,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7941
{
Step s(m,0x7f7941,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7942
{
Step s(m,0x7f7942,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7944
{
Step s(m,0x7f7944,5);
return s.call(0x7f78e0,0x7f6a70,0x7f7949);
}
L7f7949:
// guest 0x7f7949
{
Step s(m,0x7f7949,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f794a
{
Step s(m,0x7f794a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f794b
{
Step s(m,0x7f794b,3);
return s.ret(4);
}
}
Transfer fn_7f7950(Machine& m,u32 pc){
switch(pc){
case 0x7f7950:goto L7f7950;
case 0x7f7998:goto L7f7998;
case 0x7f79b9:goto L7f79b9;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7950:
// guest 0x7f7950
{
Step s(m,0x7f7950,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7951
{
Step s(m,0x7f7951,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7952
{
Step s(m,0x7f7952,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7954
{
Step s(m,0x7f7954,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7957
{
Step s(m,0x7f7957,2);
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
// guest 0x7f7959
{
Step s(m,0x7f7959,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f795f;
}
// guest 0x7f795b
{
Step s(m,0x7f795b,2);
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
// guest 0x7f795d
{
Step s(m,0x7f795d,2);
s.retire();
goto L7f7967;
}
L7f795f:
// guest 0x7f795f
{
Step s(m,0x7f795f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7962
{
Step s(m,0x7f7962,2);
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
// guest 0x7f7964
{
Step s(m,0x7f7964,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
L7f7967:
// guest 0x7f7967
{
Step s(m,0x7f7967,2);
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
// guest 0x7f7969
{
Step s(m,0x7f7969,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f79a7;
}
// guest 0x7f796b
{
Step s(m,0x7f796b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f796e
{
Step s(m,0x7f796e,2);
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
// guest 0x7f7970
{
Step s(m,0x7f7970,3);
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
// guest 0x7f7973
{
Step s(m,0x7f7973,2);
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
// guest 0x7f7975
{
Step s(m,0x7f7975,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f79a7;
}
// guest 0x7f7977
{
Step s(m,0x7f7977,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f797b
{
Step s(m,0x7f797b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f797f
{
Step s(m,0x7f797f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7980
{
Step s(m,0x7f7980,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7983
{
Step s(m,0x7f7983,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f7988
{
Step s(m,0x7f7988,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f798c
{
Step s(m,0x7f798c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f798d
{
Step s(m,0x7f798d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f798e
{
Step s(m,0x7f798e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f798f
{
Step s(m,0x7f798f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7990
{
Step s(m,0x7f7990,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7992
{
Step s(m,0x7f7992,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7993
{
Step s(m,0x7f7993,5);
return s.call(0x7f7950,0x7c2d70,0x7f7998);
}
L7f7998:
// guest 0x7f7998
{
Step s(m,0x7f7998,3);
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
// guest 0x7f799b
{
Step s(m,0x7f799b,3);
s.set_flag(512,carry(s.reg(28,4),0x8u,32));
s.set_flag(516,((s.reg(28,4)^0x8u^(s.reg(28,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x8u,32));
s.put(28,4,add(s.reg(28,4),0x8u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7f799e
{
Step s(m,0x7f799e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f79a1
{
Step s(m,0x7f79a1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f79a2
{
Step s(m,0x7f79a2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f79a3
{
Step s(m,0x7f79a3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f79a4
{
Step s(m,0x7f79a4,3);
return s.ret(4);
}
L7f79a7:
// guest 0x7f79a7
{
Step s(m,0x7f79a7,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f79ab
{
Step s(m,0x7f79ab,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f79ae
{
Step s(m,0x7f79ae,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f79af
{
Step s(m,0x7f79af,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f79b1
{
Step s(m,0x7f79b1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f79b2
{
Step s(m,0x7f79b2,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f79b4
{
Step s(m,0x7f79b4,5);
return s.call(0x7f7950,0x7f6cd0,0x7f79b9);
}
L7f79b9:
// guest 0x7f79b9
{
Step s(m,0x7f79b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f79ba
{
Step s(m,0x7f79ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7f79bb
{
Step s(m,0x7f79bb,3);
return s.ret(4);
}
}
Transfer fn_7f7bd0(Machine& m,u32 pc){
switch(pc){
case 0x7f7bd0:goto L7f7bd0;
case 0x7f7bf6:goto L7f7bf6;
case 0x7f7c16:goto L7f7c16;
case 0x7f7c42:goto L7f7c42;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7bd0:
// guest 0x7f7bd0
{
Step s(m,0x7f7bd0,3);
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
// guest 0x7f7bd3
{
Step s(m,0x7f7bd3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7bd4
{
Step s(m,0x7f7bd4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7bd5
{
Step s(m,0x7f7bd5,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7bd9
{
Step s(m,0x7f7bd9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7bda
{
Step s(m,0x7f7bda,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x7f7bdc
{
Step s(m,0x7f7bdc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7bdd
{
Step s(m,0x7f7bdd,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7bdf
{
Step s(m,0x7f7bdf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L7f7be2:
// guest 0x7f7be2
{
Step s(m,0x7f7be2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7f7be4
{
Step s(m,0x7f7be4,3);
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
// guest 0x7f7be7
{
Step s(m,0x7f7be7,2);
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
// guest 0x7f7be9
{
Step s(m,0x7f7be9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7be2;
}
// guest 0x7f7beb
{
Step s(m,0x7f7beb,2);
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
// guest 0x7f7bed
{
Step s(m,0x7f7bed,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(12,4,t0);
s.retire();
}
// guest 0x7f7bf0
{
Step s(m,0x7f7bf0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7bf1
{
Step s(m,0x7f7bf1,5);
return s.call(0x7f7bd0,0x694b89,0x7f7bf6);
}
L7f7bf6:
// guest 0x7f7bf6
{
Step s(m,0x7f7bf6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7bfa
{
Step s(m,0x7f7bfa,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7bfe
{
Step s(m,0x7f7bfe,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f7c00
{
Step s(m,0x7f7c00,3);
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
// guest 0x7f7c03
{
Step s(m,0x7f7c03,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f7c07
{
Step s(m,0x7f7c07,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7c0b
{
Step s(m,0x7f7c0b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x7f7c0e
{
Step s(m,0x7f7c0e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c0f
{
Step s(m,0x7f7c0f,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7c11
{
Step s(m,0x7f7c11,5);
return s.call(0x7f7bd0,0x7f78e0,0x7f7c16);
}
L7f7c16:
// guest 0x7f7c16
{
Step s(m,0x7f7c16,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7c19
{
Step s(m,0x7f7c19,2);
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
// guest 0x7f7c1b
{
Step s(m,0x7f7c1b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7c21;
}
// guest 0x7f7c1d
{
Step s(m,0x7f7c1d,2);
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
// guest 0x7f7c1f
{
Step s(m,0x7f7c1f,2);
s.retire();
goto L7f7c29;
}
L7f7c21:
// guest 0x7f7c21
{
Step s(m,0x7f7c21,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7c24
{
Step s(m,0x7f7c24,2);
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
// guest 0x7f7c26
{
Step s(m,0x7f7c26,3);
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
L7f7c29:
// guest 0x7f7c29
{
Step s(m,0x7f7c29,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7c2c
{
Step s(m,0x7f7c2c,4);
[[maybe_unused]] const Word t0=add(0xfffffff8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(4,4,t3);
s.retire();
}
// guest 0x7f7c30
{
Step s(m,0x7f7c30,4);
[[maybe_unused]] const Word t0=add(0xfffffff8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7c34
{
Step s(m,0x7f7c34,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7c38
{
Step s(m,0x7f7c38,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c39
{
Step s(m,0x7f7c39,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c3a
{
Step s(m,0x7f7c3a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c3b
{
Step s(m,0x7f7c3b,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x7f7c3d
{
Step s(m,0x7f7c3d,5);
return s.call(0x7f7bd0,0x695030,0x7f7c42);
}
L7f7c42:
// guest 0x7f7c42
{
Step s(m,0x7f7c42,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f7c44
{
Step s(m,0x7f7c44,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7c47
{
Step s(m,0x7f7c47,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7c4a
{
Step s(m,0x7f7c4a,5);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,sext(t1,16,32));
s.retire();
}
// guest 0x7f7c4f
{
Step s(m,0x7f7c4f,5);
[[maybe_unused]] const Word t0=add(0x38u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(28,4,zext(t1,8,32));
s.retire();
}
// guest 0x7f7c54
{
Step s(m,0x7f7c54,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7c57
{
Step s(m,0x7f7c57,3);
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
// guest 0x7f7c5a
{
Step s(m,0x7f7c5a,3);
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
// guest 0x7f7c5d
{
Step s(m,0x7f7c5d,2);
s.put(8,4,invert(s.reg(8,4),32));
s.retire();
}
// guest 0x7f7c5f
{
Step s(m,0x7f7c5f,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7c63
{
Step s(m,0x7f7c63,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7c64
{
Step s(m,0x7f7c64,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7c66
{
Step s(m,0x7f7c66,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7c67
{
Step s(m,0x7f7c67,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7c68
{
Step s(m,0x7f7c68,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7c69
{
Step s(m,0x7f7c69,3);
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
// guest 0x7f7c6c
{
Step s(m,0x7f7c6c,3);
return s.ret(20);
}
}
Transfer fn_7f7c70(Machine& m,u32 pc){
switch(pc){
case 0x7f7c70:goto L7f7c70;
case 0x7f7cc4:goto L7f7cc4;
case 0x7f7cda:goto L7f7cda;
case 0x7f7d27:goto L7f7d27;
case 0x7f7d8c:goto L7f7d8c;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7c70:
// guest 0x7f7c70
{
Step s(m,0x7f7c70,3);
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
// guest 0x7f7c73
{
Step s(m,0x7f7c73,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7c77
{
Step s(m,0x7f7c77,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7c7b
{
Step s(m,0x7f7c7b,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c7c
{
Step s(m,0x7f7c7c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c7d
{
Step s(m,0x7f7c7d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c7e
{
Step s(m,0x7f7c7e,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7c80
{
Step s(m,0x7f7c80,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7c84
{
Step s(m,0x7f7c84,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7c87
{
Step s(m,0x7f7c87,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7c8a
{
Step s(m,0x7f7c8a,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7c8e
{
Step s(m,0x7f7c8e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7c8f
{
Step s(m,0x7f7c8f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x7f7c91
{
Step s(m,0x7f7c91,2);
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
// guest 0x7f7c93
{
Step s(m,0x7f7c93,3);
s.put(0,4,sext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x7f7c96
{
Step s(m,0x7f7c96,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7c9a
{
Step s(m,0x7f7c9a,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7c9e
{
Step s(m,0x7f7c9e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f7ca0
{
Step s(m,0x7f7ca0,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7ca4
{
Step s(m,0x7f7ca4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x7f7ca6
{
Step s(m,0x7f7ca6,2);
[[maybe_unused]] const Word t0=s.reg(0,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f7ca8
{
Step s(m,0x7f7ca8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f7cac
{
Step s(m,0x7f7cac,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7d5d;
}
L7f7cb2:
// guest 0x7f7cb2
{
Step s(m,0x7f7cb2,5);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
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
// guest 0x7f7cb7
{
Step s(m,0x7f7cb7,5);
[[maybe_unused]] const Word t0=0x200u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7cbc
{
Step s(m,0x7f7cbc,3);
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
// guest 0x7f7cbf
{
Step s(m,0x7f7cbf,5);
return s.call(0x7f7c70,0x694fd8,0x7f7cc4);
}
L7f7cc4:
// guest 0x7f7cc4
{
Step s(m,0x7f7cc4,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x7f7cc6
{
Step s(m,0x7f7cc6,3);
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
// guest 0x7f7cc9
{
Step s(m,0x7f7cc9,2);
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
// guest 0x7f7ccb
{
Step s(m,0x7f7ccb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7cdf;
}
// guest 0x7f7ccd
{
Step s(m,0x7f7ccd,5);
[[maybe_unused]] const Word t0=0x200u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7cd2
{
Step s(m,0x7f7cd2,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7cd4
{
Step s(m,0x7f7cd4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7cd5
{
Step s(m,0x7f7cd5,5);
return s.call(0x7f7c70,0x695020,0x7f7cda);
}
L7f7cda:
// guest 0x7f7cda
{
Step s(m,0x7f7cda,3);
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
// guest 0x7f7cdd
{
Step s(m,0x7f7cdd,2);
s.retire();
goto L7f7ce1;
}
L7f7cdf:
// guest 0x7f7cdf
{
Step s(m,0x7f7cdf,2);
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
L7f7ce1:
// guest 0x7f7ce1
{
Step s(m,0x7f7ce1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7ce4
{
Step s(m,0x7f7ce4,2);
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
// guest 0x7f7ce6
{
Step s(m,0x7f7ce6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7cea
{
Step s(m,0x7f7cea,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7cf0;
}
// guest 0x7f7cec
{
Step s(m,0x7f7cec,2);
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
// guest 0x7f7cee
{
Step s(m,0x7f7cee,2);
s.retire();
goto L7f7cf8;
}
L7f7cf0:
// guest 0x7f7cf0
{
Step s(m,0x7f7cf0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7cf3
{
Step s(m,0x7f7cf3,2);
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
// guest 0x7f7cf5
{
Step s(m,0x7f7cf5,3);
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
L7f7cf8:
// guest 0x7f7cf8
{
Step s(m,0x7f7cf8,2);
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
// guest 0x7f7cfa
{
Step s(m,0x7f7cfa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7d15;
}
// guest 0x7f7cfc
{
Step s(m,0x7f7cfc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7cff
{
Step s(m,0x7f7cff,2);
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
// guest 0x7f7d01
{
Step s(m,0x7f7d01,3);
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
// guest 0x7f7d04
{
Step s(m,0x7f7d04,2);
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
// guest 0x7f7d06
{
Step s(m,0x7f7d06,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7d15;
}
// guest 0x7f7d08
{
Step s(m,0x7f7d08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7d0b
{
Step s(m,0x7f7d0b,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f7d0d
{
Step s(m,0x7f7d0d,3);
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
// guest 0x7f7d10
{
Step s(m,0x7f7d10,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7d13
{
Step s(m,0x7f7d13,2);
s.retire();
goto L7f7d27;
}
L7f7d15:
// guest 0x7f7d15
{
Step s(m,0x7f7d15,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7d18
{
Step s(m,0x7f7d18,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f7d1c
{
Step s(m,0x7f7d1c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d1d
{
Step s(m,0x7f7d1d,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d1f
{
Step s(m,0x7f7d1f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d20
{
Step s(m,0x7f7d20,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7d22
{
Step s(m,0x7f7d22,5);
return s.call(0x7f7c70,0x7f64a0,0x7f7d27);
}
L7f7d27:
// guest 0x7f7d27
{
Step s(m,0x7f7d27,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7d2a
{
Step s(m,0x7f7d2a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7d2d
{
Step s(m,0x7f7d2d,3);
s.put(0,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x7f7d30
{
Step s(m,0x7f7d30,3);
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
// guest 0x7f7d33
{
Step s(m,0x7f7d33,3);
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
// guest 0x7f7d36
{
Step s(m,0x7f7d36,3);
s.put(4,4,zext(s.reg(8,2),16,32));
s.retire();
}
// guest 0x7f7d39
{
Step s(m,0x7f7d39,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7d3d
{
Step s(m,0x7f7d3d,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7d41
{
Step s(m,0x7f7d41,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7d45
{
Step s(m,0x7f7d45,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f7d47
{
Step s(m,0x7f7d47,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x7f7d49
{
Step s(m,0x7f7d49,2);
[[maybe_unused]] const Word t0=s.reg(0,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f7d4b
{
Step s(m,0x7f7d4b,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7d4f
{
Step s(m,0x7f7d4f,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7cb2;
}
// guest 0x7f7d55
{
Step s(m,0x7f7d55,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7d59
{
Step s(m,0x7f7d59,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
L7f7d5d:
// guest 0x7f7d5d
{
Step s(m,0x7f7d5d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7d60
{
Step s(m,0x7f7d60,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7d64
{
Step s(m,0x7f7d64,3);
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
// guest 0x7f7d67
{
Step s(m,0x7f7d67,3);
s.put(0,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x7f7d6a
{
Step s(m,0x7f7d6a,2);
s.put(8,4,invert(s.reg(8,4),32));
s.retire();
}
// guest 0x7f7d6c
{
Step s(m,0x7f7d6c,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7d70
{
Step s(m,0x7f7d70,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7d74
{
Step s(m,0x7f7d74,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7d78
{
Step s(m,0x7f7d78,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7d7c
{
Step s(m,0x7f7d7c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d7d
{
Step s(m,0x7f7d7d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d7e
{
Step s(m,0x7f7d7e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d7f
{
Step s(m,0x7f7d7f,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7d83
{
Step s(m,0x7f7d83,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d84
{
Step s(m,0x7f7d84,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7d85
{
Step s(m,0x7f7d85,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7d87
{
Step s(m,0x7f7d87,5);
return s.call(0x7f7c70,0x7f7bd0,0x7f7d8c);
}
L7f7d8c:
// guest 0x7f7d8c
{
Step s(m,0x7f7d8c,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f7d8e
{
Step s(m,0x7f7d8e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7d8f
{
Step s(m,0x7f7d8f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7d90
{
Step s(m,0x7f7d90,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7d91
{
Step s(m,0x7f7d91,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7d92
{
Step s(m,0x7f7d92,3);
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
// guest 0x7f7d95
{
Step s(m,0x7f7d95,3);
return s.ret(24);
}
}
Transfer fn_7f7da0(Machine& m,u32 pc){
switch(pc){
case 0x7f7da0:goto L7f7da0;
case 0x7f7dc6:goto L7f7dc6;
case 0x7f7de6:goto L7f7de6;
case 0x7f7e12:goto L7f7e12;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7da0:
// guest 0x7f7da0
{
Step s(m,0x7f7da0,3);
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
// guest 0x7f7da3
{
Step s(m,0x7f7da3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7da4
{
Step s(m,0x7f7da4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7da5
{
Step s(m,0x7f7da5,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7da9
{
Step s(m,0x7f7da9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7daa
{
Step s(m,0x7f7daa,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x7f7dac
{
Step s(m,0x7f7dac,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7dad
{
Step s(m,0x7f7dad,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7daf
{
Step s(m,0x7f7daf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L7f7db2:
// guest 0x7f7db2
{
Step s(m,0x7f7db2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7f7db4
{
Step s(m,0x7f7db4,3);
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
// guest 0x7f7db7
{
Step s(m,0x7f7db7,2);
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
// guest 0x7f7db9
{
Step s(m,0x7f7db9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7db2;
}
// guest 0x7f7dbb
{
Step s(m,0x7f7dbb,2);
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
// guest 0x7f7dbd
{
Step s(m,0x7f7dbd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(12,4,t0);
s.retire();
}
// guest 0x7f7dc0
{
Step s(m,0x7f7dc0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7dc1
{
Step s(m,0x7f7dc1,5);
return s.call(0x7f7da0,0x694b89,0x7f7dc6);
}
L7f7dc6:
// guest 0x7f7dc6
{
Step s(m,0x7f7dc6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7dca
{
Step s(m,0x7f7dca,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7dce
{
Step s(m,0x7f7dce,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f7dd0
{
Step s(m,0x7f7dd0,3);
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
// guest 0x7f7dd3
{
Step s(m,0x7f7dd3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f7dd7
{
Step s(m,0x7f7dd7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7ddb
{
Step s(m,0x7f7ddb,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x7f7dde
{
Step s(m,0x7f7dde,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7ddf
{
Step s(m,0x7f7ddf,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7de1
{
Step s(m,0x7f7de1,5);
return s.call(0x7f7da0,0x7f7950,0x7f7de6);
}
L7f7de6:
// guest 0x7f7de6
{
Step s(m,0x7f7de6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7de9
{
Step s(m,0x7f7de9,2);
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
// guest 0x7f7deb
{
Step s(m,0x7f7deb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7df1;
}
// guest 0x7f7ded
{
Step s(m,0x7f7ded,2);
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
// guest 0x7f7def
{
Step s(m,0x7f7def,2);
s.retire();
goto L7f7df9;
}
L7f7df1:
// guest 0x7f7df1
{
Step s(m,0x7f7df1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7df4
{
Step s(m,0x7f7df4,2);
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
// guest 0x7f7df6
{
Step s(m,0x7f7df6,3);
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
L7f7df9:
// guest 0x7f7df9
{
Step s(m,0x7f7df9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7dfc
{
Step s(m,0x7f7dfc,4);
[[maybe_unused]] const Word t0=add(0xfffffff8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(4,4,t3);
s.retire();
}
// guest 0x7f7e00
{
Step s(m,0x7f7e00,4);
[[maybe_unused]] const Word t0=add(0xfffffff8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7e04
{
Step s(m,0x7f7e04,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7e08
{
Step s(m,0x7f7e08,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e09
{
Step s(m,0x7f7e09,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e0a
{
Step s(m,0x7f7e0a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e0b
{
Step s(m,0x7f7e0b,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x7f7e0d
{
Step s(m,0x7f7e0d,5);
return s.call(0x7f7da0,0x695030,0x7f7e12);
}
L7f7e12:
// guest 0x7f7e12
{
Step s(m,0x7f7e12,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f7e14
{
Step s(m,0x7f7e14,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7e17
{
Step s(m,0x7f7e17,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7e1a
{
Step s(m,0x7f7e1a,5);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,sext(t1,16,32));
s.retire();
}
// guest 0x7f7e1f
{
Step s(m,0x7f7e1f,5);
[[maybe_unused]] const Word t0=add(0x38u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(28,4,zext(t1,8,32));
s.retire();
}
// guest 0x7f7e24
{
Step s(m,0x7f7e24,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7e27
{
Step s(m,0x7f7e27,3);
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
// guest 0x7f7e2a
{
Step s(m,0x7f7e2a,3);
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
// guest 0x7f7e2d
{
Step s(m,0x7f7e2d,2);
s.put(8,4,invert(s.reg(8,4),32));
s.retire();
}
// guest 0x7f7e2f
{
Step s(m,0x7f7e2f,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7e33
{
Step s(m,0x7f7e33,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7e34
{
Step s(m,0x7f7e34,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7e36
{
Step s(m,0x7f7e36,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7e37
{
Step s(m,0x7f7e37,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7e38
{
Step s(m,0x7f7e38,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7e39
{
Step s(m,0x7f7e39,3);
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
// guest 0x7f7e3c
{
Step s(m,0x7f7e3c,3);
return s.ret(20);
}
}
Transfer fn_7f7e40(Machine& m,u32 pc){
switch(pc){
case 0x7f7e40:goto L7f7e40;
case 0x7f7e94:goto L7f7e94;
case 0x7f7eaa:goto L7f7eaa;
case 0x7f7ef7:goto L7f7ef7;
case 0x7f7f5c:goto L7f7f5c;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f7e40:
// guest 0x7f7e40
{
Step s(m,0x7f7e40,3);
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
// guest 0x7f7e43
{
Step s(m,0x7f7e43,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7e47
{
Step s(m,0x7f7e47,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7e4b
{
Step s(m,0x7f7e4b,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e4c
{
Step s(m,0x7f7e4c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e4d
{
Step s(m,0x7f7e4d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e4e
{
Step s(m,0x7f7e4e,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f7e50
{
Step s(m,0x7f7e50,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7e54
{
Step s(m,0x7f7e54,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7e57
{
Step s(m,0x7f7e57,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7e5a
{
Step s(m,0x7f7e5a,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7e5e
{
Step s(m,0x7f7e5e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e5f
{
Step s(m,0x7f7e5f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x7f7e61
{
Step s(m,0x7f7e61,2);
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
// guest 0x7f7e63
{
Step s(m,0x7f7e63,3);
s.put(0,4,sext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x7f7e66
{
Step s(m,0x7f7e66,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f7e6a
{
Step s(m,0x7f7e6a,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7e6e
{
Step s(m,0x7f7e6e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f7e70
{
Step s(m,0x7f7e70,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7e74
{
Step s(m,0x7f7e74,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x7f7e76
{
Step s(m,0x7f7e76,2);
[[maybe_unused]] const Word t0=s.reg(0,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f7e78
{
Step s(m,0x7f7e78,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f7e7c
{
Step s(m,0x7f7e7c,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7f2d;
}
L7f7e82:
// guest 0x7f7e82
{
Step s(m,0x7f7e82,5);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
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
// guest 0x7f7e87
{
Step s(m,0x7f7e87,5);
[[maybe_unused]] const Word t0=0x200u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7e8c
{
Step s(m,0x7f7e8c,3);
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
// guest 0x7f7e8f
{
Step s(m,0x7f7e8f,5);
return s.call(0x7f7e40,0x694fd8,0x7f7e94);
}
L7f7e94:
// guest 0x7f7e94
{
Step s(m,0x7f7e94,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x7f7e96
{
Step s(m,0x7f7e96,3);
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
// guest 0x7f7e99
{
Step s(m,0x7f7e99,2);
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
// guest 0x7f7e9b
{
Step s(m,0x7f7e9b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7eaf;
}
// guest 0x7f7e9d
{
Step s(m,0x7f7e9d,5);
[[maybe_unused]] const Word t0=0x200u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7ea2
{
Step s(m,0x7f7ea2,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7ea4
{
Step s(m,0x7f7ea4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7ea5
{
Step s(m,0x7f7ea5,5);
return s.call(0x7f7e40,0x695020,0x7f7eaa);
}
L7f7eaa:
// guest 0x7f7eaa
{
Step s(m,0x7f7eaa,3);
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
// guest 0x7f7ead
{
Step s(m,0x7f7ead,2);
s.retire();
goto L7f7eb1;
}
L7f7eaf:
// guest 0x7f7eaf
{
Step s(m,0x7f7eaf,2);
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
L7f7eb1:
// guest 0x7f7eb1
{
Step s(m,0x7f7eb1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7eb4
{
Step s(m,0x7f7eb4,2);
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
// guest 0x7f7eb6
{
Step s(m,0x7f7eb6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7eba
{
Step s(m,0x7f7eba,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7ec0;
}
// guest 0x7f7ebc
{
Step s(m,0x7f7ebc,2);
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
// guest 0x7f7ebe
{
Step s(m,0x7f7ebe,2);
s.retire();
goto L7f7ec8;
}
L7f7ec0:
// guest 0x7f7ec0
{
Step s(m,0x7f7ec0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7ec3
{
Step s(m,0x7f7ec3,2);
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
// guest 0x7f7ec5
{
Step s(m,0x7f7ec5,3);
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
L7f7ec8:
// guest 0x7f7ec8
{
Step s(m,0x7f7ec8,2);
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
// guest 0x7f7eca
{
Step s(m,0x7f7eca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7ee5;
}
// guest 0x7f7ecc
{
Step s(m,0x7f7ecc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7ecf
{
Step s(m,0x7f7ecf,2);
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
// guest 0x7f7ed1
{
Step s(m,0x7f7ed1,3);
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
// guest 0x7f7ed4
{
Step s(m,0x7f7ed4,2);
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
// guest 0x7f7ed6
{
Step s(m,0x7f7ed6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f7ee5;
}
// guest 0x7f7ed8
{
Step s(m,0x7f7ed8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7edb
{
Step s(m,0x7f7edb,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f7edd
{
Step s(m,0x7f7edd,3);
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
// guest 0x7f7ee0
{
Step s(m,0x7f7ee0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7ee3
{
Step s(m,0x7f7ee3,2);
s.retire();
goto L7f7ef7;
}
L7f7ee5:
// guest 0x7f7ee5
{
Step s(m,0x7f7ee5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7ee8
{
Step s(m,0x7f7ee8,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f7eec
{
Step s(m,0x7f7eec,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7eed
{
Step s(m,0x7f7eed,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7eef
{
Step s(m,0x7f7eef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7ef0
{
Step s(m,0x7f7ef0,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7ef2
{
Step s(m,0x7f7ef2,5);
return s.call(0x7f7e40,0x7f6660,0x7f7ef7);
}
L7f7ef7:
// guest 0x7f7ef7
{
Step s(m,0x7f7ef7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7efa
{
Step s(m,0x7f7efa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7efd
{
Step s(m,0x7f7efd,3);
s.put(0,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x7f7f00
{
Step s(m,0x7f7f00,3);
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
// guest 0x7f7f03
{
Step s(m,0x7f7f03,3);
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
// guest 0x7f7f06
{
Step s(m,0x7f7f06,3);
s.put(4,4,zext(s.reg(8,2),16,32));
s.retire();
}
// guest 0x7f7f09
{
Step s(m,0x7f7f09,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7f0d
{
Step s(m,0x7f7f0d,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7f11
{
Step s(m,0x7f7f11,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7f15
{
Step s(m,0x7f7f15,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f7f17
{
Step s(m,0x7f7f17,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x7f7f19
{
Step s(m,0x7f7f19,2);
[[maybe_unused]] const Word t0=s.reg(0,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f7f1b
{
Step s(m,0x7f7f1b,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f7f1f
{
Step s(m,0x7f7f1f,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f7e82;
}
// guest 0x7f7f25
{
Step s(m,0x7f7f25,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7f29
{
Step s(m,0x7f7f29,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
L7f7f2d:
// guest 0x7f7f2d
{
Step s(m,0x7f7f2d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
s.put(8,4,sub(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7f7f30
{
Step s(m,0x7f7f30,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7f34
{
Step s(m,0x7f7f34,3);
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
// guest 0x7f7f37
{
Step s(m,0x7f7f37,3);
s.put(0,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x7f7f3a
{
Step s(m,0x7f7f3a,2);
s.put(8,4,invert(s.reg(8,4),32));
s.retire();
}
// guest 0x7f7f3c
{
Step s(m,0x7f7f3c,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,2);
s.store(t1,2,t2);
s.retire();
}
// guest 0x7f7f40
{
Step s(m,0x7f7f40,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f7f44
{
Step s(m,0x7f7f44,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f7f48
{
Step s(m,0x7f7f48,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7f4c
{
Step s(m,0x7f7f4c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7f4d
{
Step s(m,0x7f7f4d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7f4e
{
Step s(m,0x7f7f4e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7f4f
{
Step s(m,0x7f7f4f,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f7f53
{
Step s(m,0x7f7f53,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7f54
{
Step s(m,0x7f7f54,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f7f55
{
Step s(m,0x7f7f55,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x7f7f57
{
Step s(m,0x7f7f57,5);
return s.call(0x7f7e40,0x7f7da0,0x7f7f5c);
}
L7f7f5c:
// guest 0x7f7f5c
{
Step s(m,0x7f7f5c,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7f7f5e
{
Step s(m,0x7f7f5e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f7f5f
{
Step s(m,0x7f7f5f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f7f60
{
Step s(m,0x7f7f60,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f7f61
{
Step s(m,0x7f7f61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f7f62
{
Step s(m,0x7f7f62,3);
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
// guest 0x7f7f65
{
Step s(m,0x7f7f65,3);
return s.ret(24);
}
}
Transfer fn_7f81d0(Machine& m,u32 pc){
switch(pc){
case 0x7f81d0:goto L7f81d0;
case 0x7f823c:goto L7f823c;
case 0x7f82db:goto L7f82db;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f81d0:
// guest 0x7f81d0
{
Step s(m,0x7f81d0,3);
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
// guest 0x7f81d3
{
Step s(m,0x7f81d3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f81d4
{
Step s(m,0x7f81d4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f81d5
{
Step s(m,0x7f81d5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f81d6
{
Step s(m,0x7f81d6,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f81da
{
Step s(m,0x7f81da,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f81db
{
Step s(m,0x7f81db,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f81de
{
Step s(m,0x7f81de,2);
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
L7f81e0:
// guest 0x7f81e0
{
Step s(m,0x7f81e0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x7f81e2
{
Step s(m,0x7f81e2,3);
s.put(20,4,zext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f81e5
{
Step s(m,0x7f81e5,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f81e8
{
Step s(m,0x7f81e8,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f81eb
{
Step s(m,0x7f81eb,3);
s.put(12,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x7f81ee
{
Step s(m,0x7f81ee,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(0,4,zext(t2,16,32));
s.retire();
}
// guest 0x7f81f2
{
Step s(m,0x7f81f2,3);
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
// guest 0x7f81f5
{
Step s(m,0x7f81f5,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,2),s.reg(0,2),16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f81f8
{
Step s(m,0x7f81f8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f81fc
{
Step s(m,0x7f81fc,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8200
{
Step s(m,0x7f8200,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7f8209;
}
// guest 0x7f8202
{
Step s(m,0x7f8202,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8204
{
Step s(m,0x7f8204,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f81e0;
}
// guest 0x7f8206
{
Step s(m,0x7f8206,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,2),s.reg(0,2),16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L7f8209:
// guest 0x7f8209
{
Step s(m,0x7f8209,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8248;
}
// guest 0x7f820b
{
Step s(m,0x7f820b,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f820f
{
Step s(m,0x7f820f,2);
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
// guest 0x7f8211
{
Step s(m,0x7f8211,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8226;
}
// guest 0x7f8213
{
Step s(m,0x7f8213,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f8216
{
Step s(m,0x7f8216,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f821a
{
Step s(m,0x7f821a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f821b
{
Step s(m,0x7f821b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f821c
{
Step s(m,0x7f821c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f821d
{
Step s(m,0x7f821d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f821f
{
Step s(m,0x7f821f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f8220
{
Step s(m,0x7f8220,3);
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
// guest 0x7f8223
{
Step s(m,0x7f8223,3);
return s.ret(12);
}
L7f8226:
// guest 0x7f8226
{
Step s(m,0x7f8226,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f822a
{
Step s(m,0x7f822a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f822e
{
Step s(m,0x7f822e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f822f
{
Step s(m,0x7f822f,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f8233
{
Step s(m,0x7f8233,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8234
{
Step s(m,0x7f8234,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8235
{
Step s(m,0x7f8235,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8236
{
Step s(m,0x7f8236,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8237
{
Step s(m,0x7f8237,5);
return s.call(0x7f81d0,0x7f7bd0,0x7f823c);
}
L7f823c:
// guest 0x7f823c
{
Step s(m,0x7f823c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f823d
{
Step s(m,0x7f823d,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f823f
{
Step s(m,0x7f823f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f8240
{
Step s(m,0x7f8240,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f8241
{
Step s(m,0x7f8241,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f8242
{
Step s(m,0x7f8242,3);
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
// guest 0x7f8245
{
Step s(m,0x7f8245,3);
return s.ret(12);
}
L7f8248:
// guest 0x7f8248
{
Step s(m,0x7f8248,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f824b
{
Step s(m,0x7f824b,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f824e
{
Step s(m,0x7f824e,2);
s.put(0,4,invert(s.reg(0,4),32));
s.retire();
}
// guest 0x7f8250
{
Step s(m,0x7f8250,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f8253
{
Step s(m,0x7f8253,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f8256
{
Step s(m,0x7f8256,2);
s.put(28,4,s.reg(24,4));
s.retire();
}
// guest 0x7f8258
{
Step s(m,0x7f8258,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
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
// guest 0x7f825c
{
Step s(m,0x7f825c,3);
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
// guest 0x7f825f
{
Step s(m,0x7f825f,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x7f8262
{
Step s(m,0x7f8262,2);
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
// guest 0x7f8264
{
Step s(m,0x7f8264,3);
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
// guest 0x7f8267
{
Step s(m,0x7f8267,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8269
{
Step s(m,0x7f8269,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f8288;
}
// guest 0x7f826b
{
Step s(m,0x7f826b,2);
s.retire();
goto L7f8270;
}
L7f8270:
// guest 0x7f8270
{
Step s(m,0x7f8270,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f8272
{
Step s(m,0x7f8272,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8284;
}
// guest 0x7f8274
{
Step s(m,0x7f8274,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x7f8276
{
Step s(m,0x7f8276,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f8278
{
Step s(m,0x7f8278,3);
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
// guest 0x7f827b
{
Step s(m,0x7f827b,3);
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
// guest 0x7f827e
{
Step s(m,0x7f827e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8280
{
Step s(m,0x7f8280,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8270;
}
// guest 0x7f8282
{
Step s(m,0x7f8282,2);
s.retire();
goto L7f8288;
}
L7f8284:
// guest 0x7f8284
{
Step s(m,0x7f8284,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8286
{
Step s(m,0x7f8286,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f82a9;
}
L7f8288:
// guest 0x7f8288
{
Step s(m,0x7f8288,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,1),s.reg(12,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f828a
{
Step s(m,0x7f828a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f82a9;
}
// guest 0x7f828c
{
Step s(m,0x7f828c,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f8290
{
Step s(m,0x7f8290,2);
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
// guest 0x7f8292
{
Step s(m,0x7f8292,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f8299;
}
// guest 0x7f8294
{
Step s(m,0x7f8294,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8296
{
Step s(m,0x7f8296,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L7f8299:
// guest 0x7f8299
{
Step s(m,0x7f8299,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f829d
{
Step s(m,0x7f829d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f829e
{
Step s(m,0x7f829e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f829f
{
Step s(m,0x7f829f,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f82a1
{
Step s(m,0x7f82a1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f82a2
{
Step s(m,0x7f82a2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f82a3
{
Step s(m,0x7f82a3,3);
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
// guest 0x7f82a6
{
Step s(m,0x7f82a6,3);
return s.ret(12);
}
L7f82a9:
// guest 0x7f82a9
{
Step s(m,0x7f82a9,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f82ad
{
Step s(m,0x7f82ad,2);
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
// guest 0x7f82af
{
Step s(m,0x7f82af,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f82c4;
}
// guest 0x7f82b1
{
Step s(m,0x7f82b1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f82b4
{
Step s(m,0x7f82b4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f82b8
{
Step s(m,0x7f82b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f82b9
{
Step s(m,0x7f82b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f82ba
{
Step s(m,0x7f82ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f82bb
{
Step s(m,0x7f82bb,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f82bd
{
Step s(m,0x7f82bd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f82be
{
Step s(m,0x7f82be,3);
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
// guest 0x7f82c1
{
Step s(m,0x7f82c1,3);
return s.ret(12);
}
L7f82c4:
// guest 0x7f82c4
{
Step s(m,0x7f82c4,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f82c8
{
Step s(m,0x7f82c8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f82cc
{
Step s(m,0x7f82cc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82cd
{
Step s(m,0x7f82cd,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82ce
{
Step s(m,0x7f82ce,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82cf
{
Step s(m,0x7f82cf,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f82d3
{
Step s(m,0x7f82d3,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82d4
{
Step s(m,0x7f82d4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82d5
{
Step s(m,0x7f82d5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82d6
{
Step s(m,0x7f82d6,5);
return s.call(0x7f81d0,0x7f7c70,0x7f82db);
}
L7f82db:
// guest 0x7f82db
{
Step s(m,0x7f82db,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f82dc
{
Step s(m,0x7f82dc,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f82de
{
Step s(m,0x7f82de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f82df
{
Step s(m,0x7f82df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f82e0
{
Step s(m,0x7f82e0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f82e1
{
Step s(m,0x7f82e1,3);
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
// guest 0x7f82e4
{
Step s(m,0x7f82e4,3);
return s.ret(12);
}
}
Transfer fn_7f82f0(Machine& m,u32 pc){
switch(pc){
case 0x7f82f0:goto L7f82f0;
case 0x7f835c:goto L7f835c;
case 0x7f83fb:goto L7f83fb;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f82f0:
// guest 0x7f82f0
{
Step s(m,0x7f82f0,3);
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
// guest 0x7f82f3
{
Step s(m,0x7f82f3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82f4
{
Step s(m,0x7f82f4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82f5
{
Step s(m,0x7f82f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82f6
{
Step s(m,0x7f82f6,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f82fa
{
Step s(m,0x7f82fa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f82fb
{
Step s(m,0x7f82fb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f82fe
{
Step s(m,0x7f82fe,2);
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
L7f8300:
// guest 0x7f8300
{
Step s(m,0x7f8300,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x7f8302
{
Step s(m,0x7f8302,3);
s.put(20,4,zext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f8305
{
Step s(m,0x7f8305,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f8308
{
Step s(m,0x7f8308,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7f830b
{
Step s(m,0x7f830b,3);
s.put(12,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x7f830e
{
Step s(m,0x7f830e,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(0,4,zext(t2,16,32));
s.retire();
}
// guest 0x7f8312
{
Step s(m,0x7f8312,3);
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
// guest 0x7f8315
{
Step s(m,0x7f8315,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,2),s.reg(0,2),16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8318
{
Step s(m,0x7f8318,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7f831c
{
Step s(m,0x7f831c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8320
{
Step s(m,0x7f8320,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7f8329;
}
// guest 0x7f8322
{
Step s(m,0x7f8322,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8324
{
Step s(m,0x7f8324,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8300;
}
// guest 0x7f8326
{
Step s(m,0x7f8326,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,2),s.reg(0,2),16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L7f8329:
// guest 0x7f8329
{
Step s(m,0x7f8329,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8368;
}
// guest 0x7f832b
{
Step s(m,0x7f832b,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f832f
{
Step s(m,0x7f832f,2);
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
// guest 0x7f8331
{
Step s(m,0x7f8331,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8346;
}
// guest 0x7f8333
{
Step s(m,0x7f8333,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7f8336
{
Step s(m,0x7f8336,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f833a
{
Step s(m,0x7f833a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f833b
{
Step s(m,0x7f833b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f833c
{
Step s(m,0x7f833c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f833d
{
Step s(m,0x7f833d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f833f
{
Step s(m,0x7f833f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f8340
{
Step s(m,0x7f8340,3);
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
// guest 0x7f8343
{
Step s(m,0x7f8343,3);
return s.ret(12);
}
L7f8346:
// guest 0x7f8346
{
Step s(m,0x7f8346,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f834a
{
Step s(m,0x7f834a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f834e
{
Step s(m,0x7f834e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f834f
{
Step s(m,0x7f834f,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f8353
{
Step s(m,0x7f8353,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8354
{
Step s(m,0x7f8354,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8355
{
Step s(m,0x7f8355,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8356
{
Step s(m,0x7f8356,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8357
{
Step s(m,0x7f8357,5);
return s.call(0x7f82f0,0x7f7da0,0x7f835c);
}
L7f835c:
// guest 0x7f835c
{
Step s(m,0x7f835c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f835d
{
Step s(m,0x7f835d,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f835f
{
Step s(m,0x7f835f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f8360
{
Step s(m,0x7f8360,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f8361
{
Step s(m,0x7f8361,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f8362
{
Step s(m,0x7f8362,3);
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
// guest 0x7f8365
{
Step s(m,0x7f8365,3);
return s.ret(12);
}
L7f8368:
// guest 0x7f8368
{
Step s(m,0x7f8368,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7f836b
{
Step s(m,0x7f836b,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7f836e
{
Step s(m,0x7f836e,2);
s.put(0,4,invert(s.reg(0,4),32));
s.retire();
}
// guest 0x7f8370
{
Step s(m,0x7f8370,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(20,4,t1);
s.retire();
}
// guest 0x7f8373
{
Step s(m,0x7f8373,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f8376
{
Step s(m,0x7f8376,2);
s.put(28,4,s.reg(24,4));
s.retire();
}
// guest 0x7f8378
{
Step s(m,0x7f8378,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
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
// guest 0x7f837c
{
Step s(m,0x7f837c,3);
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
// guest 0x7f837f
{
Step s(m,0x7f837f,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x7f8382
{
Step s(m,0x7f8382,2);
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
// guest 0x7f8384
{
Step s(m,0x7f8384,3);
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
// guest 0x7f8387
{
Step s(m,0x7f8387,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f8389
{
Step s(m,0x7f8389,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f83a8;
}
// guest 0x7f838b
{
Step s(m,0x7f838b,2);
s.retire();
goto L7f8390;
}
L7f8390:
// guest 0x7f8390
{
Step s(m,0x7f8390,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(s.reg(12,1),t0,8));
s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7f8392
{
Step s(m,0x7f8392,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f83a4;
}
// guest 0x7f8394
{
Step s(m,0x7f8394,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x7f8396
{
Step s(m,0x7f8396,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x7f8398
{
Step s(m,0x7f8398,3);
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
// guest 0x7f839b
{
Step s(m,0x7f839b,3);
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
// guest 0x7f839e
{
Step s(m,0x7f839e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f83a0
{
Step s(m,0x7f83a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8390;
}
// guest 0x7f83a2
{
Step s(m,0x7f83a2,2);
s.retire();
goto L7f83a8;
}
L7f83a4:
// guest 0x7f83a4
{
Step s(m,0x7f83a4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),s.reg(8,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f83a6
{
Step s(m,0x7f83a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f83c9;
}
L7f83a8:
// guest 0x7f83a8
{
Step s(m,0x7f83a8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,1),s.reg(12,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7f83aa
{
Step s(m,0x7f83aa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f83c9;
}
// guest 0x7f83ac
{
Step s(m,0x7f83ac,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f83b0
{
Step s(m,0x7f83b0,2);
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
// guest 0x7f83b2
{
Step s(m,0x7f83b2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f83b9;
}
// guest 0x7f83b4
{
Step s(m,0x7f83b4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f83b6
{
Step s(m,0x7f83b6,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L7f83b9:
// guest 0x7f83b9
{
Step s(m,0x7f83b9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f83bd
{
Step s(m,0x7f83bd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f83be
{
Step s(m,0x7f83be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f83bf
{
Step s(m,0x7f83bf,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f83c1
{
Step s(m,0x7f83c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f83c2
{
Step s(m,0x7f83c2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f83c3
{
Step s(m,0x7f83c3,3);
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
// guest 0x7f83c6
{
Step s(m,0x7f83c6,3);
return s.ret(12);
}
L7f83c9:
// guest 0x7f83c9
{
Step s(m,0x7f83c9,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f83cd
{
Step s(m,0x7f83cd,2);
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
// guest 0x7f83cf
{
Step s(m,0x7f83cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f83e4;
}
// guest 0x7f83d1
{
Step s(m,0x7f83d1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f83d4
{
Step s(m,0x7f83d4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7f83d8
{
Step s(m,0x7f83d8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f83d9
{
Step s(m,0x7f83d9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f83da
{
Step s(m,0x7f83da,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f83db
{
Step s(m,0x7f83db,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7f83dd
{
Step s(m,0x7f83dd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f83de
{
Step s(m,0x7f83de,3);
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
// guest 0x7f83e1
{
Step s(m,0x7f83e1,3);
return s.ret(12);
}
L7f83e4:
// guest 0x7f83e4
{
Step s(m,0x7f83e4,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f83e8
{
Step s(m,0x7f83e8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7f83ec
{
Step s(m,0x7f83ec,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83ed
{
Step s(m,0x7f83ed,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83ee
{
Step s(m,0x7f83ee,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83ef
{
Step s(m,0x7f83ef,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7f83f3
{
Step s(m,0x7f83f3,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83f4
{
Step s(m,0x7f83f4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83f5
{
Step s(m,0x7f83f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f83f6
{
Step s(m,0x7f83f6,5);
return s.call(0x7f82f0,0x7f7e40,0x7f83fb);
}
L7f83fb:
// guest 0x7f83fb
{
Step s(m,0x7f83fb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7f83fc
{
Step s(m,0x7f83fc,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f83fe
{
Step s(m,0x7f83fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f83ff
{
Step s(m,0x7f83ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7f8400
{
Step s(m,0x7f8400,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7f8401
{
Step s(m,0x7f8401,3);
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
// guest 0x7f8404
{
Step s(m,0x7f8404,3);
return s.ret(12);
}
}
Transfer fn_7f8410(Machine& m,u32 pc){
switch(pc){
case 0x7f8410:goto L7f8410;
case 0x7f8452:goto L7f8452;
case 0x7f848d:goto L7f848d;
case 0x7f84b6:goto L7f84b6;
case 0x7f84f1:goto L7f84f1;
case 0x7f851a:goto L7f851a;
case 0x7f8555:goto L7f8555;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f8410:
// guest 0x7f8410
{
Step s(m,0x7f8410,5);
s.put(0,4,s.load(0xa702d4u,4));
s.retire();
}
// guest 0x7f8415
{
Step s(m,0x7f8415,3);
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
// guest 0x7f8418
{
Step s(m,0x7f8418,3);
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
// guest 0x7f841b
{
Step s(m,0x7f841b,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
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
// guest 0x7f841e
{
Step s(m,0x7f841e,5);
s.store(0xa702d4u,4,s.reg(0,4));
s.retire();
}
// guest 0x7f8423
{
Step s(m,0x7f8423,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8555;
}
// guest 0x7f8429
{
Step s(m,0x7f8429,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f842d
{
Step s(m,0x7f842d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f842e
{
Step s(m,0x7f842e,5);
[[maybe_unused]] const Word t0=0x98e77fu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8433
{
Step s(m,0x7f8433,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8437
{
Step s(m,0x7f8437,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8438
{
Step s(m,0x7f8438,5);
s.put(4,4,0xa70274u);
s.retire();
}
// guest 0x7f843d
{
Step s(m,0x7f843d,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x98e77fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8445
{
Step s(m,0x7f8445,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f844d
{
Step s(m,0x7f844d,5);
return s.call(0x7f8410,0x7f81d0,0x7f8452);
}
L7f8452:
// guest 0x7f8452
{
Step s(m,0x7f8452,6);
s.put(4,4,s.load(0xa70288u,4));
s.retire();
}
// guest 0x7f8458
{
Step s(m,0x7f8458,2);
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
// guest 0x7f845a
{
Step s(m,0x7f845a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8460;
}
// guest 0x7f845c
{
Step s(m,0x7f845c,2);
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
// guest 0x7f845e
{
Step s(m,0x7f845e,2);
s.retire();
goto L7f846a;
}
L7f8460:
// guest 0x7f8460
{
Step s(m,0x7f8460,5);
s.put(0,4,s.load(0xa7028cu,4));
s.retire();
}
// guest 0x7f8465
{
Step s(m,0x7f8465,2);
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
// guest 0x7f8467
{
Step s(m,0x7f8467,3);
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
L7f846a:
// guest 0x7f846a
{
Step s(m,0x7f846a,3);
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
// guest 0x7f846d
{
Step s(m,0x7f846d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f8471
{
Step s(m,0x7f8471,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8475
{
Step s(m,0x7f8475,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8476
{
Step s(m,0x7f8476,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f847a
{
Step s(m,0x7f847a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f847b
{
Step s(m,0x7f847b,5);
s.put(4,4,0xa70294u);
s.retire();
}
// guest 0x7f8480
{
Step s(m,0x7f8480,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8488
{
Step s(m,0x7f8488,5);
return s.call(0x7f8410,0x7f52d0,0x7f848d);
}
L7f848d:
// guest 0x7f848d
{
Step s(m,0x7f848d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8491
{
Step s(m,0x7f8491,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8492
{
Step s(m,0x7f8492,5);
[[maybe_unused]] const Word t0=0x8ce8d3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8497
{
Step s(m,0x7f8497,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f849b
{
Step s(m,0x7f849b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f849c
{
Step s(m,0x7f849c,5);
s.put(4,4,0xa70274u);
s.retire();
}
// guest 0x7f84a1
{
Step s(m,0x7f84a1,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x8ce8d3u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f84a9
{
Step s(m,0x7f84a9,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x2u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f84b1
{
Step s(m,0x7f84b1,5);
return s.call(0x7f8410,0x7f81d0,0x7f84b6);
}
L7f84b6:
// guest 0x7f84b6
{
Step s(m,0x7f84b6,6);
s.put(4,4,s.load(0xa70288u,4));
s.retire();
}
// guest 0x7f84bc
{
Step s(m,0x7f84bc,2);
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
// guest 0x7f84be
{
Step s(m,0x7f84be,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f84c4;
}
// guest 0x7f84c0
{
Step s(m,0x7f84c0,2);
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
// guest 0x7f84c2
{
Step s(m,0x7f84c2,2);
s.retire();
goto L7f84ce;
}
L7f84c4:
// guest 0x7f84c4
{
Step s(m,0x7f84c4,5);
s.put(0,4,s.load(0xa7028cu,4));
s.retire();
}
// guest 0x7f84c9
{
Step s(m,0x7f84c9,2);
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
// guest 0x7f84cb
{
Step s(m,0x7f84cb,3);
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
L7f84ce:
// guest 0x7f84ce
{
Step s(m,0x7f84ce,3);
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
// guest 0x7f84d1
{
Step s(m,0x7f84d1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f84d5
{
Step s(m,0x7f84d5,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f84d9
{
Step s(m,0x7f84d9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f84da
{
Step s(m,0x7f84da,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f84de
{
Step s(m,0x7f84de,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f84df
{
Step s(m,0x7f84df,5);
s.put(4,4,0xa70294u);
s.retire();
}
// guest 0x7f84e4
{
Step s(m,0x7f84e4,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x2u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f84ec
{
Step s(m,0x7f84ec,5);
return s.call(0x7f8410,0x7f52d0,0x7f84f1);
}
L7f84f1:
// guest 0x7f84f1
{
Step s(m,0x7f84f1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f84f5
{
Step s(m,0x7f84f5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f84f6
{
Step s(m,0x7f84f6,5);
[[maybe_unused]] const Word t0=0x98e75fu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f84fb
{
Step s(m,0x7f84fb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f84ff
{
Step s(m,0x7f84ff,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8500
{
Step s(m,0x7f8500,5);
s.put(4,4,0xa70274u);
s.retire();
}
// guest 0x7f8505
{
Step s(m,0x7f8505,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x98e75fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f850d
{
Step s(m,0x7f850d,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8515
{
Step s(m,0x7f8515,5);
return s.call(0x7f8410,0x7f81d0,0x7f851a);
}
L7f851a:
// guest 0x7f851a
{
Step s(m,0x7f851a,6);
s.put(4,4,s.load(0xa70288u,4));
s.retire();
}
// guest 0x7f8520
{
Step s(m,0x7f8520,2);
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
// guest 0x7f8522
{
Step s(m,0x7f8522,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8528;
}
// guest 0x7f8524
{
Step s(m,0x7f8524,2);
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
// guest 0x7f8526
{
Step s(m,0x7f8526,2);
s.retire();
goto L7f8532;
}
L7f8528:
// guest 0x7f8528
{
Step s(m,0x7f8528,5);
s.put(0,4,s.load(0xa7028cu,4));
s.retire();
}
// guest 0x7f852d
{
Step s(m,0x7f852d,2);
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
// guest 0x7f852f
{
Step s(m,0x7f852f,3);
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
L7f8532:
// guest 0x7f8532
{
Step s(m,0x7f8532,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8536
{
Step s(m,0x7f8536,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8537
{
Step s(m,0x7f8537,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f853b
{
Step s(m,0x7f853b,3);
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
// guest 0x7f853e
{
Step s(m,0x7f853e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f853f
{
Step s(m,0x7f853f,5);
s.put(4,4,0xa70294u);
s.retire();
}
// guest 0x7f8544
{
Step s(m,0x7f8544,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f854c
{
Step s(m,0x7f854c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8550
{
Step s(m,0x7f8550,5);
return s.call(0x7f8410,0x7f52d0,0x7f8555);
}
L7f8555:
// guest 0x7f8555
{
Step s(m,0x7f8555,3);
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
// guest 0x7f8558
{
Step s(m,0x7f8558,1);
return s.ret(0);
}
}
Transfer fn_7f8560(Machine& m,u32 pc){
switch(pc){
case 0x7f8560:goto L7f8560;
case 0x7f85a2:goto L7f85a2;
case 0x7f85dd:goto L7f85dd;
case 0x7f8606:goto L7f8606;
case 0x7f8641:goto L7f8641;
case 0x7f866a:goto L7f866a;
case 0x7f86a5:goto L7f86a5;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f8560:
// guest 0x7f8560
{
Step s(m,0x7f8560,5);
s.put(0,4,s.load(0xa702d8u,4));
s.retire();
}
// guest 0x7f8565
{
Step s(m,0x7f8565,3);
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
// guest 0x7f8568
{
Step s(m,0x7f8568,3);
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
// guest 0x7f856b
{
Step s(m,0x7f856b,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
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
// guest 0x7f856e
{
Step s(m,0x7f856e,5);
s.store(0xa702d8u,4,s.reg(0,4));
s.retire();
}
// guest 0x7f8573
{
Step s(m,0x7f8573,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f86a5;
}
// guest 0x7f8579
{
Step s(m,0x7f8579,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f857d
{
Step s(m,0x7f857d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f857e
{
Step s(m,0x7f857e,5);
[[maybe_unused]] const Word t0=0x98f189u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8583
{
Step s(m,0x7f8583,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8587
{
Step s(m,0x7f8587,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8588
{
Step s(m,0x7f8588,5);
s.put(4,4,0xa702a0u);
s.retire();
}
// guest 0x7f858d
{
Step s(m,0x7f858d,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x98f189u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8595
{
Step s(m,0x7f8595,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f859d
{
Step s(m,0x7f859d,5);
return s.call(0x7f8560,0x7f82f0,0x7f85a2);
}
L7f85a2:
// guest 0x7f85a2
{
Step s(m,0x7f85a2,6);
s.put(4,4,s.load(0xa702b4u,4));
s.retire();
}
// guest 0x7f85a8
{
Step s(m,0x7f85a8,2);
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
// guest 0x7f85aa
{
Step s(m,0x7f85aa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f85b0;
}
// guest 0x7f85ac
{
Step s(m,0x7f85ac,2);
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
// guest 0x7f85ae
{
Step s(m,0x7f85ae,2);
s.retire();
goto L7f85ba;
}
L7f85b0:
// guest 0x7f85b0
{
Step s(m,0x7f85b0,5);
s.put(0,4,s.load(0xa702b8u,4));
s.retire();
}
// guest 0x7f85b5
{
Step s(m,0x7f85b5,2);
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
// guest 0x7f85b7
{
Step s(m,0x7f85b7,3);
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
L7f85ba:
// guest 0x7f85ba
{
Step s(m,0x7f85ba,3);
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
// guest 0x7f85bd
{
Step s(m,0x7f85bd,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f85c1
{
Step s(m,0x7f85c1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f85c5
{
Step s(m,0x7f85c5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f85c6
{
Step s(m,0x7f85c6,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f85ca
{
Step s(m,0x7f85ca,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f85cb
{
Step s(m,0x7f85cb,5);
s.put(4,4,0xa702c0u);
s.retire();
}
// guest 0x7f85d0
{
Step s(m,0x7f85d0,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f85d8
{
Step s(m,0x7f85d8,5);
return s.call(0x7f8560,0x7f5390,0x7f85dd);
}
L7f85dd:
// guest 0x7f85dd
{
Step s(m,0x7f85dd,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f85e1
{
Step s(m,0x7f85e1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f85e2
{
Step s(m,0x7f85e2,5);
[[maybe_unused]] const Word t0=0x98f17du;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f85e7
{
Step s(m,0x7f85e7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f85eb
{
Step s(m,0x7f85eb,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f85ec
{
Step s(m,0x7f85ec,5);
s.put(4,4,0xa702a0u);
s.retire();
}
// guest 0x7f85f1
{
Step s(m,0x7f85f1,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x98f17du;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f85f9
{
Step s(m,0x7f85f9,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8601
{
Step s(m,0x7f8601,5);
return s.call(0x7f8560,0x7f82f0,0x7f8606);
}
L7f8606:
// guest 0x7f8606
{
Step s(m,0x7f8606,6);
s.put(4,4,s.load(0xa702b4u,4));
s.retire();
}
// guest 0x7f860c
{
Step s(m,0x7f860c,2);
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
// guest 0x7f860e
{
Step s(m,0x7f860e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8614;
}
// guest 0x7f8610
{
Step s(m,0x7f8610,2);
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
// guest 0x7f8612
{
Step s(m,0x7f8612,2);
s.retire();
goto L7f861e;
}
L7f8614:
// guest 0x7f8614
{
Step s(m,0x7f8614,5);
s.put(0,4,s.load(0xa702b8u,4));
s.retire();
}
// guest 0x7f8619
{
Step s(m,0x7f8619,2);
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
// guest 0x7f861b
{
Step s(m,0x7f861b,3);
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
L7f861e:
// guest 0x7f861e
{
Step s(m,0x7f861e,3);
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
// guest 0x7f8621
{
Step s(m,0x7f8621,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8625
{
Step s(m,0x7f8625,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f8629
{
Step s(m,0x7f8629,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f862a
{
Step s(m,0x7f862a,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f862e
{
Step s(m,0x7f862e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f862f
{
Step s(m,0x7f862f,5);
s.put(4,4,0xa702c0u);
s.retire();
}
// guest 0x7f8634
{
Step s(m,0x7f8634,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f863c
{
Step s(m,0x7f863c,5);
return s.call(0x7f8560,0x7f5390,0x7f8641);
}
L7f8641:
// guest 0x7f8641
{
Step s(m,0x7f8641,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f8645
{
Step s(m,0x7f8645,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8646
{
Step s(m,0x7f8646,5);
[[maybe_unused]] const Word t0=0x98f16du;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f864b
{
Step s(m,0x7f864b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7f864f
{
Step s(m,0x7f864f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8650
{
Step s(m,0x7f8650,5);
s.put(4,4,0xa702a0u);
s.retire();
}
// guest 0x7f8655
{
Step s(m,0x7f8655,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x98f16du;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f865d
{
Step s(m,0x7f865d,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x2u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f8665
{
Step s(m,0x7f8665,5);
return s.call(0x7f8560,0x7f82f0,0x7f866a);
}
L7f866a:
// guest 0x7f866a
{
Step s(m,0x7f866a,6);
s.put(4,4,s.load(0xa702b4u,4));
s.retire();
}
// guest 0x7f8670
{
Step s(m,0x7f8670,2);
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
// guest 0x7f8672
{
Step s(m,0x7f8672,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7f8678;
}
// guest 0x7f8674
{
Step s(m,0x7f8674,2);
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
// guest 0x7f8676
{
Step s(m,0x7f8676,2);
s.retire();
goto L7f8682;
}
L7f8678:
// guest 0x7f8678
{
Step s(m,0x7f8678,5);
s.put(0,4,s.load(0xa702b8u,4));
s.retire();
}
// guest 0x7f867d
{
Step s(m,0x7f867d,2);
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
// guest 0x7f867f
{
Step s(m,0x7f867f,3);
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
L7f8682:
// guest 0x7f8682
{
Step s(m,0x7f8682,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7f8686
{
Step s(m,0x7f8686,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f8687
{
Step s(m,0x7f8687,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7f868b
{
Step s(m,0x7f868b,3);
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
// guest 0x7f868e
{
Step s(m,0x7f868e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f868f
{
Step s(m,0x7f868f,5);
s.put(4,4,0xa702c0u);
s.retire();
}
// guest 0x7f8694
{
Step s(m,0x7f8694,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x2u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f869c
{
Step s(m,0x7f869c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7f86a0
{
Step s(m,0x7f86a0,5);
return s.call(0x7f8560,0x7f5390,0x7f86a5);
}
L7f86a5:
// guest 0x7f86a5
{
Step s(m,0x7f86a5,3);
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
// guest 0x7f86a8
{
Step s(m,0x7f86a8,1);
return s.ret(0);
}
}
Transfer fn_7f9090(Machine& m,u32 pc){
switch(pc){
case 0x7f9090:goto L7f9090;
case 0x7f9098:goto L7f9098;
case 0x7f90a5:goto L7f90a5;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f9090:
// guest 0x7f9090
{
Step s(m,0x7f9090,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f9091
{
Step s(m,0x7f9091,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f9093
{
Step s(m,0x7f9093,5);
return s.call(0x7f9090,0x7f8f60,0x7f9098);
}
L7f9098:
// guest 0x7f9098
{
Step s(m,0x7f9098,5);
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
// guest 0x7f909d
{
Step s(m,0x7f909d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f90a8;
}
// guest 0x7f909f
{
Step s(m,0x7f909f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f90a0
{
Step s(m,0x7f90a0,5);
return s.call(0x7f9090,0x694fc6,0x7f90a5);
}
L7f90a5:
// guest 0x7f90a5
{
Step s(m,0x7f90a5,3);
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
L7f90a8:
// guest 0x7f90a8
{
Step s(m,0x7f90a8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f90aa
{
Step s(m,0x7f90aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f90ab
{
Step s(m,0x7f90ab,3);
return s.ret(4);
}
}
Transfer fn_7f9a40(Machine& m,u32 pc){
switch(pc){
case 0x7f9a40:goto L7f9a40;
case 0x7f9a48:goto L7f9a48;
case 0x7f9a55:goto L7f9a55;
default: throw Fault{Stop::unknown_pc,pc};
}
L7f9a40:
// guest 0x7f9a40
{
Step s(m,0x7f9a40,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f9a41
{
Step s(m,0x7f9a41,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7f9a43
{
Step s(m,0x7f9a43,5);
return s.call(0x7f9a40,0x7e66b0,0x7f9a48);
}
L7f9a48:
// guest 0x7f9a48
{
Step s(m,0x7f9a48,5);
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
// guest 0x7f9a4d
{
Step s(m,0x7f9a4d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7f9a58;
}
// guest 0x7f9a4f
{
Step s(m,0x7f9a4f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7f9a50
{
Step s(m,0x7f9a50,5);
return s.call(0x7f9a40,0x694fc6,0x7f9a55);
}
L7f9a55:
// guest 0x7f9a55
{
Step s(m,0x7f9a55,3);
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
L7f9a58:
// guest 0x7f9a58
{
Step s(m,0x7f9a58,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7f9a5a
{
Step s(m,0x7f9a5a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7f9a5b
{
Step s(m,0x7f9a5b,3);
return s.ret(4);
}
}
Transfer fn_7fa120(Machine& m,u32 pc){
switch(pc){
case 0x7fa120:goto L7fa120;
case 0x7fa15e:goto L7fa15e;
case 0x7fa184:goto L7fa184;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fa120:
// guest 0x7fa120
{
Step s(m,0x7fa120,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fa123
{
Step s(m,0x7fa123,2);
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
// guest 0x7fa125
{
Step s(m,0x7fa125,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fa12b;
}
// guest 0x7fa127
{
Step s(m,0x7fa127,2);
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
// guest 0x7fa129
{
Step s(m,0x7fa129,2);
s.retire();
goto L7fa133;
}
L7fa12b:
// guest 0x7fa12b
{
Step s(m,0x7fa12b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fa12e
{
Step s(m,0x7fa12e,2);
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
// guest 0x7fa130
{
Step s(m,0x7fa130,3);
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
L7fa133:
// guest 0x7fa133
{
Step s(m,0x7fa133,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa134
{
Step s(m,0x7fa134,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7fa138
{
Step s(m,0x7fa138,2);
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
// guest 0x7fa13a
{
Step s(m,0x7fa13a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa13b
{
Step s(m,0x7fa13b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fa163;
}
// guest 0x7fa13d
{
Step s(m,0x7fa13d,2);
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
// guest 0x7fa13f
{
Step s(m,0x7fa13f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fa145;
}
// guest 0x7fa141
{
Step s(m,0x7fa141,2);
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
// guest 0x7fa143
{
Step s(m,0x7fa143,2);
s.retire();
goto L7fa14d;
}
L7fa145:
// guest 0x7fa145
{
Step s(m,0x7fa145,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fa148
{
Step s(m,0x7fa148,2);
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
// guest 0x7fa14a
{
Step s(m,0x7fa14a,3);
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
L7fa14d:
// guest 0x7fa14d
{
Step s(m,0x7fa14d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fa150
{
Step s(m,0x7fa150,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7fa154
{
Step s(m,0x7fa154,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa155
{
Step s(m,0x7fa155,2);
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
// guest 0x7fa157
{
Step s(m,0x7fa157,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa158
{
Step s(m,0x7fa158,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa159
{
Step s(m,0x7fa159,5);
return s.call(0x7fa120,0x7f9ce0,0x7fa15e);
}
L7fa15e:
// guest 0x7fa15e
{
Step s(m,0x7fa15e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fa15f
{
Step s(m,0x7fa15f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fa160
{
Step s(m,0x7fa160,3);
return s.ret(8);
}
L7fa163:
// guest 0x7fa163
{
Step s(m,0x7fa163,2);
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
// guest 0x7fa165
{
Step s(m,0x7fa165,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7fa184;
}
// guest 0x7fa167
{
Step s(m,0x7fa167,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7fa16a
{
Step s(m,0x7fa16a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7fa16c
{
Step s(m,0x7fa16c,2);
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
// guest 0x7fa16e
{
Step s(m,0x7fa16e,3);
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
// guest 0x7fa171
{
Step s(m,0x7fa171,2);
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
// guest 0x7fa173
{
Step s(m,0x7fa173,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fa184;
}
// guest 0x7fa175
{
Step s(m,0x7fa175,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fa178
{
Step s(m,0x7fa178,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa179
{
Step s(m,0x7fa179,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa17a
{
Step s(m,0x7fa17a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7fa17e
{
Step s(m,0x7fa17e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fa17f
{
Step s(m,0x7fa17f,5);
return s.call(0x7fa120,0x80b670,0x7fa184);
}
L7fa184:
// guest 0x7fa184
{
Step s(m,0x7fa184,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fa185
{
Step s(m,0x7fa185,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fa186
{
Step s(m,0x7fa186,3);
return s.ret(8);
}
}
Transfer fn_7fb450(Machine& m,u32 pc){
switch(pc){
case 0x7fb450:goto L7fb450;
case 0x7fb473:goto L7fb473;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fb450:
// guest 0x7fb450
{
Step s(m,0x7fb450,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb451
{
Step s(m,0x7fb451,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fb455
{
Step s(m,0x7fb455,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x7fb459
{
Step s(m,0x7fb459,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7fb45c
{
Step s(m,0x7fb45c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb45d
{
Step s(m,0x7fb45d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fb461
{
Step s(m,0x7fb461,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb462
{
Step s(m,0x7fb462,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fb466
{
Step s(m,0x7fb466,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb467
{
Step s(m,0x7fb467,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7fb46b
{
Step s(m,0x7fb46b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb46c
{
Step s(m,0x7fb46c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb46d
{
Step s(m,0x7fb46d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fb46e
{
Step s(m,0x7fb46e,5);
return s.call(0x7fb450,0x621710,0x7fb473);
}
L7fb473:
// guest 0x7fb473
{
Step s(m,0x7fb473,3);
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
// guest 0x7fb476
{
Step s(m,0x7fb476,3);
return s.ret(12);
}
}
Transfer fn_7fba50(Machine& m,u32 pc){
switch(pc){
case 0x7fba50:goto L7fba50;
case 0x7fba8e:goto L7fba8e;
case 0x7fbab4:goto L7fbab4;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fba50:
// guest 0x7fba50
{
Step s(m,0x7fba50,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fba53
{
Step s(m,0x7fba53,2);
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
// guest 0x7fba55
{
Step s(m,0x7fba55,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fba5b;
}
// guest 0x7fba57
{
Step s(m,0x7fba57,2);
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
// guest 0x7fba59
{
Step s(m,0x7fba59,2);
s.retire();
goto L7fba63;
}
L7fba5b:
// guest 0x7fba5b
{
Step s(m,0x7fba5b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fba5e
{
Step s(m,0x7fba5e,2);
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
// guest 0x7fba60
{
Step s(m,0x7fba60,3);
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
L7fba63:
// guest 0x7fba63
{
Step s(m,0x7fba63,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fba64
{
Step s(m,0x7fba64,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7fba68
{
Step s(m,0x7fba68,2);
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
// guest 0x7fba6a
{
Step s(m,0x7fba6a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fba6b
{
Step s(m,0x7fba6b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fba93;
}
// guest 0x7fba6d
{
Step s(m,0x7fba6d,2);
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
// guest 0x7fba6f
{
Step s(m,0x7fba6f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fba75;
}
// guest 0x7fba71
{
Step s(m,0x7fba71,2);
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
// guest 0x7fba73
{
Step s(m,0x7fba73,2);
s.retire();
goto L7fba7d;
}
L7fba75:
// guest 0x7fba75
{
Step s(m,0x7fba75,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fba78
{
Step s(m,0x7fba78,2);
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
// guest 0x7fba7a
{
Step s(m,0x7fba7a,3);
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
L7fba7d:
// guest 0x7fba7d
{
Step s(m,0x7fba7d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fba80
{
Step s(m,0x7fba80,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7fba84
{
Step s(m,0x7fba84,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fba85
{
Step s(m,0x7fba85,2);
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
// guest 0x7fba87
{
Step s(m,0x7fba87,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fba88
{
Step s(m,0x7fba88,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fba89
{
Step s(m,0x7fba89,5);
return s.call(0x7fba50,0x7fb610,0x7fba8e);
}
L7fba8e:
// guest 0x7fba8e
{
Step s(m,0x7fba8e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fba8f
{
Step s(m,0x7fba8f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fba90
{
Step s(m,0x7fba90,3);
return s.ret(8);
}
L7fba93:
// guest 0x7fba93
{
Step s(m,0x7fba93,2);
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
// guest 0x7fba95
{
Step s(m,0x7fba95,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7fbab4;
}
// guest 0x7fba97
{
Step s(m,0x7fba97,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7fba9a
{
Step s(m,0x7fba9a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7fba9c
{
Step s(m,0x7fba9c,2);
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
// guest 0x7fba9e
{
Step s(m,0x7fba9e,3);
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
// guest 0x7fbaa1
{
Step s(m,0x7fbaa1,2);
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
// guest 0x7fbaa3
{
Step s(m,0x7fbaa3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fbab4;
}
// guest 0x7fbaa5
{
Step s(m,0x7fbaa5,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fbaa8
{
Step s(m,0x7fbaa8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fbaa9
{
Step s(m,0x7fbaa9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fbaaa
{
Step s(m,0x7fbaaa,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7fbaae
{
Step s(m,0x7fbaae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fbaaf
{
Step s(m,0x7fbaaf,5);
return s.call(0x7fba50,0x80b670,0x7fbab4);
}
L7fbab4:
// guest 0x7fbab4
{
Step s(m,0x7fbab4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fbab5
{
Step s(m,0x7fbab5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fbab6
{
Step s(m,0x7fbab6,3);
return s.ret(8);
}
}
Transfer fn_7fdae0(Machine& m,u32 pc){
switch(pc){
case 0x7fdae0:goto L7fdae0;
case 0x7fdb1e:goto L7fdb1e;
case 0x7fdb44:goto L7fdb44;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fdae0:
// guest 0x7fdae0
{
Step s(m,0x7fdae0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fdae3
{
Step s(m,0x7fdae3,2);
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
// guest 0x7fdae5
{
Step s(m,0x7fdae5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fdaeb;
}
// guest 0x7fdae7
{
Step s(m,0x7fdae7,2);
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
// guest 0x7fdae9
{
Step s(m,0x7fdae9,2);
s.retire();
goto L7fdaf3;
}
L7fdaeb:
// guest 0x7fdaeb
{
Step s(m,0x7fdaeb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fdaee
{
Step s(m,0x7fdaee,2);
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
// guest 0x7fdaf0
{
Step s(m,0x7fdaf0,3);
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
L7fdaf3:
// guest 0x7fdaf3
{
Step s(m,0x7fdaf3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdaf4
{
Step s(m,0x7fdaf4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7fdaf8
{
Step s(m,0x7fdaf8,2);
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
// guest 0x7fdafa
{
Step s(m,0x7fdafa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdafb
{
Step s(m,0x7fdafb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fdb23;
}
// guest 0x7fdafd
{
Step s(m,0x7fdafd,2);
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
// guest 0x7fdaff
{
Step s(m,0x7fdaff,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fdb05;
}
// guest 0x7fdb01
{
Step s(m,0x7fdb01,2);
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
// guest 0x7fdb03
{
Step s(m,0x7fdb03,2);
s.retire();
goto L7fdb0d;
}
L7fdb05:
// guest 0x7fdb05
{
Step s(m,0x7fdb05,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fdb08
{
Step s(m,0x7fdb08,2);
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
// guest 0x7fdb0a
{
Step s(m,0x7fdb0a,3);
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
L7fdb0d:
// guest 0x7fdb0d
{
Step s(m,0x7fdb0d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fdb10
{
Step s(m,0x7fdb10,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7fdb14
{
Step s(m,0x7fdb14,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb15
{
Step s(m,0x7fdb15,2);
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
// guest 0x7fdb17
{
Step s(m,0x7fdb17,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb18
{
Step s(m,0x7fdb18,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb19
{
Step s(m,0x7fdb19,5);
return s.call(0x7fdae0,0x7fd6a0,0x7fdb1e);
}
L7fdb1e:
// guest 0x7fdb1e
{
Step s(m,0x7fdb1e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fdb1f
{
Step s(m,0x7fdb1f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fdb20
{
Step s(m,0x7fdb20,3);
return s.ret(8);
}
L7fdb23:
// guest 0x7fdb23
{
Step s(m,0x7fdb23,2);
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
// guest 0x7fdb25
{
Step s(m,0x7fdb25,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7fdb44;
}
// guest 0x7fdb27
{
Step s(m,0x7fdb27,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7fdb2a
{
Step s(m,0x7fdb2a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7fdb2c
{
Step s(m,0x7fdb2c,2);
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
// guest 0x7fdb2e
{
Step s(m,0x7fdb2e,3);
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
// guest 0x7fdb31
{
Step s(m,0x7fdb31,2);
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
// guest 0x7fdb33
{
Step s(m,0x7fdb33,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fdb44;
}
// guest 0x7fdb35
{
Step s(m,0x7fdb35,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fdb38
{
Step s(m,0x7fdb38,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb39
{
Step s(m,0x7fdb39,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb3a
{
Step s(m,0x7fdb3a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7fdb3e
{
Step s(m,0x7fdb3e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fdb3f
{
Step s(m,0x7fdb3f,5);
return s.call(0x7fdae0,0x80b670,0x7fdb44);
}
L7fdb44:
// guest 0x7fdb44
{
Step s(m,0x7fdb44,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7fdb45
{
Step s(m,0x7fdb45,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fdb46
{
Step s(m,0x7fdb46,3);
return s.ret(8);
}
}
Transfer fn_7fe550(Machine& m,u32 pc){
switch(pc){
case 0x7fe550:goto L7fe550;
case 0x7fe56a:goto L7fe56a;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fe550:
// guest 0x7fe550
{
Step s(m,0x7fe550,3);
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
// guest 0x7fe553
{
Step s(m,0x7fe553,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fe554
{
Step s(m,0x7fe554,5);
[[maybe_unused]] const Word t0=0x98f688u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fe559
{
Step s(m,0x7fe559,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7fe55d
{
Step s(m,0x7fe55d,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7fe55f
{
Step s(m,0x7fe55f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7fe563
{
Step s(m,0x7fe563,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fe564
{
Step s(m,0x7fe564,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fe565
{
Step s(m,0x7fe565,5);
return s.call(0x7fe550,0x6578b0,0x7fe56a);
}
L7fe56a:
// guest 0x7fe56a
{
Step s(m,0x7fe56a,3);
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
// guest 0x7fe56d
{
Step s(m,0x7fe56d,2);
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
// guest 0x7fe56f
{
Step s(m,0x7fe56f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fe58b;
}
// guest 0x7fe571
{
Step s(m,0x7fe571,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7fe574
{
Step s(m,0x7fe574,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fe578
{
Step s(m,0x7fe578,3);
s.set_flag(512,carry(s.reg(4,4),0x34u,32));
s.set_flag(516,((s.reg(4,4)^0x34u^(s.reg(4,4)+0x34u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x34u,32));
s.put(4,4,add(s.reg(4,4),0x34u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7fe57b
{
Step s(m,0x7fe57b,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x7fe57d
{
Step s(m,0x7fe57d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fe581
{
Step s(m,0x7fe581,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7fe584
{
Step s(m,0x7fe584,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fe588
{
Step s(m,0x7fe588,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L7fe58b:
// guest 0x7fe58b
{
Step s(m,0x7fe58b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7fe58c
{
Step s(m,0x7fe58c,3);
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
// guest 0x7fe58f
{
Step s(m,0x7fe58f,3);
return s.ret(4);
}
}
Transfer fn_7fefd0(Machine& m,u32 pc){
switch(pc){
case 0x7fefd0:goto L7fefd0;
case 0x7ff00e:goto L7ff00e;
case 0x7ff034:goto L7ff034;
default: throw Fault{Stop::unknown_pc,pc};
}
L7fefd0:
// guest 0x7fefd0
{
Step s(m,0x7fefd0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7fefd3
{
Step s(m,0x7fefd3,2);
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
// guest 0x7fefd5
{
Step s(m,0x7fefd5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7fefdb;
}
// guest 0x7fefd7
{
Step s(m,0x7fefd7,2);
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
// guest 0x7fefd9
{
Step s(m,0x7fefd9,2);
s.retire();
goto L7fefe3;
}
L7fefdb:
// guest 0x7fefdb
{
Step s(m,0x7fefdb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7fefde
{
Step s(m,0x7fefde,2);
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
// guest 0x7fefe0
{
Step s(m,0x7fefe0,3);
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
L7fefe3:
// guest 0x7fefe3
{
Step s(m,0x7fefe3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fefe4
{
Step s(m,0x7fefe4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7fefe8
{
Step s(m,0x7fefe8,2);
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
// guest 0x7fefea
{
Step s(m,0x7fefea,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7fefeb
{
Step s(m,0x7fefeb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7ff013;
}
// guest 0x7fefed
{
Step s(m,0x7fefed,2);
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
// guest 0x7fefef
{
Step s(m,0x7fefef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7feff5;
}
// guest 0x7feff1
{
Step s(m,0x7feff1,2);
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
// guest 0x7feff3
{
Step s(m,0x7feff3,2);
s.retire();
goto L7feffd;
}
L7feff5:
// guest 0x7feff5
{
Step s(m,0x7feff5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7feff8
{
Step s(m,0x7feff8,2);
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
// guest 0x7feffa
{
Step s(m,0x7feffa,3);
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
L7feffd:
// guest 0x7feffd
{
Step s(m,0x7feffd,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7ff000
{
Step s(m,0x7ff000,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x7ff004
{
Step s(m,0x7ff004,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff005
{
Step s(m,0x7ff005,2);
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
// guest 0x7ff007
{
Step s(m,0x7ff007,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff008
{
Step s(m,0x7ff008,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff009
{
Step s(m,0x7ff009,5);
return s.call(0x7fefd0,0x7feb90,0x7ff00e);
}
L7ff00e:
// guest 0x7ff00e
{
Step s(m,0x7ff00e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7ff00f
{
Step s(m,0x7ff00f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7ff010
{
Step s(m,0x7ff010,3);
return s.ret(8);
}
L7ff013:
// guest 0x7ff013
{
Step s(m,0x7ff013,2);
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
// guest 0x7ff015
{
Step s(m,0x7ff015,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7ff034;
}
// guest 0x7ff017
{
Step s(m,0x7ff017,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7ff01a
{
Step s(m,0x7ff01a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7ff01c
{
Step s(m,0x7ff01c,2);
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
// guest 0x7ff01e
{
Step s(m,0x7ff01e,3);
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
// guest 0x7ff021
{
Step s(m,0x7ff021,2);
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
// guest 0x7ff023
{
Step s(m,0x7ff023,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7ff034;
}
// guest 0x7ff025
{
Step s(m,0x7ff025,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7ff028
{
Step s(m,0x7ff028,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff029
{
Step s(m,0x7ff029,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff02a
{
Step s(m,0x7ff02a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7ff02e
{
Step s(m,0x7ff02e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7ff02f
{
Step s(m,0x7ff02f,5);
return s.call(0x7fefd0,0x80b670,0x7ff034);
}
L7ff034:
// guest 0x7ff034
{
Step s(m,0x7ff034,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7ff035
{
Step s(m,0x7ff035,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7ff036
{
Step s(m,0x7ff036,3);
return s.ret(8);
}
}
}
