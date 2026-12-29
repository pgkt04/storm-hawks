#include "machine.hpp"
namespace pcode::integer {
Transfer fn_4b0c00(Machine& m,u32 pc){
switch(pc){
case 0x4b0c00:goto L4b0c00;
case 0x4b0c5e:goto L4b0c5e;
case 0x4b0c76:goto L4b0c76;
case 0x4b0c95:goto L4b0c95;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b0c00:
// guest 0x4b0c00
{
Step s(m,0x4b0c00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c01
{
Step s(m,0x4b0c01,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c02
{
Step s(m,0x4b0c02,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0c06
{
Step s(m,0x4b0c06,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c07
{
Step s(m,0x4b0c07,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c08
{
Step s(m,0x4b0c08,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b0c0a
{
Step s(m,0x4b0c0a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0c0d
{
Step s(m,0x4b0c0d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0c10
{
Step s(m,0x4b0c10,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0c14
{
Step s(m,0x4b0c14,2);
s.put(4,1,0x1u);
s.retire();
}
// guest 0x4b0c16
{
Step s(m,0x4b0c16,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0c1a
{
Step s(m,0x4b0c1a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0c3d;
}
// guest 0x4b0c1c
{
Step s(m,0x4b0c1c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0c1f
{
Step s(m,0x4b0c1f,1);
s.retire();
}
L4b0c20:
// guest 0x4b0c20
{
Step s(m,0x4b0c20,3);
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
// guest 0x4b0c23
{
Step s(m,0x4b0c23,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0c25
{
Step s(m,0x4b0c25,3);
s.put(4,1,s.flag(512));
s.retire();
}
// guest 0x4b0c28
{
Step s(m,0x4b0c28,2);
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
// guest 0x4b0c2a
{
Step s(m,0x4b0c2a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0c2e
{
Step s(m,0x4b0c2e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0c34;
}
// guest 0x4b0c30
{
Step s(m,0x4b0c30,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0c32
{
Step s(m,0x4b0c32,2);
s.retire();
goto L4b0c37;
}
L4b0c34:
// guest 0x4b0c34
{
Step s(m,0x4b0c34,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L4b0c37:
// guest 0x4b0c37
{
Step s(m,0x4b0c37,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0c3b
{
Step s(m,0x4b0c3b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0c20;
}
L4b0c3d:
// guest 0x4b0c3d
{
Step s(m,0x4b0c3d,2);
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
// guest 0x4b0c3f
{
Step s(m,0x4b0c3f,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0c41
{
Step s(m,0x4b0c41,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0c45
{
Step s(m,0x4b0c45,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0c7a;
}
// guest 0x4b0c47
{
Step s(m,0x4b0c47,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0c4a
{
Step s(m,0x4b0c4a,2);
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
// guest 0x4b0c4c
{
Step s(m,0x4b0c4c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0c50
{
Step s(m,0x4b0c50,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0c71;
}
// guest 0x4b0c52
{
Step s(m,0x4b0c52,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c53
{
Step s(m,0x4b0c53,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c54
{
Step s(m,0x4b0c54,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c56
{
Step s(m,0x4b0c56,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c57
{
Step s(m,0x4b0c57,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0c59
{
Step s(m,0x4b0c59,5);
return s.call(0x4b0c00,0x4b0420,0x4b0c5e);
}
L4b0c5e:
// guest 0x4b0c5e
{
Step s(m,0x4b0c5e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0c60
{
Step s(m,0x4b0c60,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0c64
{
Step s(m,0x4b0c64,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0c65
{
Step s(m,0x4b0c65,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0c66
{
Step s(m,0x4b0c66,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0c6a
{
Step s(m,0x4b0c6a,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0c6c
{
Step s(m,0x4b0c6c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0c6d
{
Step s(m,0x4b0c6d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0c6e
{
Step s(m,0x4b0c6e,3);
return s.ret(8);
}
L4b0c71:
// guest 0x4b0c71
{
Step s(m,0x4b0c71,5);
return s.call(0x4b0c00,0x442c50,0x4b0c76);
}
L4b0c76:
// guest 0x4b0c76
{
Step s(m,0x4b0c76,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L4b0c7a:
// guest 0x4b0c7a
{
Step s(m,0x4b0c7a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0c7d
{
Step s(m,0x4b0c7d,3);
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
// guest 0x4b0c80
{
Step s(m,0x4b0c80,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ca8;
}
// guest 0x4b0c82
{
Step s(m,0x4b0c82,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0c86
{
Step s(m,0x4b0c86,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c87
{
Step s(m,0x4b0c87,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c88
{
Step s(m,0x4b0c88,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c89
{
Step s(m,0x4b0c89,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0c8d
{
Step s(m,0x4b0c8d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0c8e
{
Step s(m,0x4b0c8e,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0c90
{
Step s(m,0x4b0c90,5);
return s.call(0x4b0c00,0x4b0420,0x4b0c95);
}
L4b0c95:
// guest 0x4b0c95
{
Step s(m,0x4b0c95,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0c97
{
Step s(m,0x4b0c97,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0c9b
{
Step s(m,0x4b0c9b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0c9c
{
Step s(m,0x4b0c9c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0c9d
{
Step s(m,0x4b0c9d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0c9f
{
Step s(m,0x4b0c9f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0ca3
{
Step s(m,0x4b0ca3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0ca4
{
Step s(m,0x4b0ca4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0ca5
{
Step s(m,0x4b0ca5,3);
return s.ret(8);
}
L4b0ca8:
// guest 0x4b0ca8
{
Step s(m,0x4b0ca8,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0cac
{
Step s(m,0x4b0cac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0cad
{
Step s(m,0x4b0cad,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0cae
{
Step s(m,0x4b0cae,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0cb2
{
Step s(m,0x4b0cb2,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0cb4
{
Step s(m,0x4b0cb4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0cb5
{
Step s(m,0x4b0cb5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0cb6
{
Step s(m,0x4b0cb6,3);
return s.ret(8);
}
}
Transfer fn_4b0cc0(Machine& m,u32 pc){
switch(pc){
case 0x4b0cc0:goto L4b0cc0;
case 0x4b0d1e:goto L4b0d1e;
case 0x4b0d36:goto L4b0d36;
case 0x4b0d55:goto L4b0d55;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b0cc0:
// guest 0x4b0cc0
{
Step s(m,0x4b0cc0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0cc1
{
Step s(m,0x4b0cc1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0cc2
{
Step s(m,0x4b0cc2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0cc6
{
Step s(m,0x4b0cc6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0cc7
{
Step s(m,0x4b0cc7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0cc8
{
Step s(m,0x4b0cc8,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b0cca
{
Step s(m,0x4b0cca,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0ccd
{
Step s(m,0x4b0ccd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0cd0
{
Step s(m,0x4b0cd0,4);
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
// guest 0x4b0cd4
{
Step s(m,0x4b0cd4,2);
s.put(4,1,0x1u);
s.retire();
}
// guest 0x4b0cd6
{
Step s(m,0x4b0cd6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0cda
{
Step s(m,0x4b0cda,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0cfd;
}
// guest 0x4b0cdc
{
Step s(m,0x4b0cdc,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0cdf
{
Step s(m,0x4b0cdf,1);
s.retire();
}
L4b0ce0:
// guest 0x4b0ce0
{
Step s(m,0x4b0ce0,3);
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
// guest 0x4b0ce3
{
Step s(m,0x4b0ce3,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0ce5
{
Step s(m,0x4b0ce5,3);
s.put(4,1,s.flag(512));
s.retire();
}
// guest 0x4b0ce8
{
Step s(m,0x4b0ce8,2);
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
// guest 0x4b0cea
{
Step s(m,0x4b0cea,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0cee
{
Step s(m,0x4b0cee,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0cf4;
}
// guest 0x4b0cf0
{
Step s(m,0x4b0cf0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0cf2
{
Step s(m,0x4b0cf2,2);
s.retire();
goto L4b0cf7;
}
L4b0cf4:
// guest 0x4b0cf4
{
Step s(m,0x4b0cf4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L4b0cf7:
// guest 0x4b0cf7
{
Step s(m,0x4b0cf7,4);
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
// guest 0x4b0cfb
{
Step s(m,0x4b0cfb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0ce0;
}
L4b0cfd:
// guest 0x4b0cfd
{
Step s(m,0x4b0cfd,2);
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
// guest 0x4b0cff
{
Step s(m,0x4b0cff,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0d01
{
Step s(m,0x4b0d01,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0d05
{
Step s(m,0x4b0d05,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0d3a;
}
// guest 0x4b0d07
{
Step s(m,0x4b0d07,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d0a
{
Step s(m,0x4b0d0a,2);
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
// guest 0x4b0d0c
{
Step s(m,0x4b0d0c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0d10
{
Step s(m,0x4b0d10,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0d31;
}
// guest 0x4b0d12
{
Step s(m,0x4b0d12,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d13
{
Step s(m,0x4b0d13,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d14
{
Step s(m,0x4b0d14,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d16
{
Step s(m,0x4b0d16,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d17
{
Step s(m,0x4b0d17,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0d19
{
Step s(m,0x4b0d19,5);
return s.call(0x4b0cc0,0x4b0610,0x4b0d1e);
}
L4b0d1e:
// guest 0x4b0d1e
{
Step s(m,0x4b0d1e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0d20
{
Step s(m,0x4b0d20,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d24
{
Step s(m,0x4b0d24,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0d25
{
Step s(m,0x4b0d25,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0d26
{
Step s(m,0x4b0d26,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0d2a
{
Step s(m,0x4b0d2a,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0d2c
{
Step s(m,0x4b0d2c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0d2d
{
Step s(m,0x4b0d2d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0d2e
{
Step s(m,0x4b0d2e,3);
return s.ret(8);
}
L4b0d31:
// guest 0x4b0d31
{
Step s(m,0x4b0d31,5);
return s.call(0x4b0cc0,0x6a3da0,0x4b0d36);
}
L4b0d36:
// guest 0x4b0d36
{
Step s(m,0x4b0d36,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L4b0d3a:
// guest 0x4b0d3a
{
Step s(m,0x4b0d3a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d3d
{
Step s(m,0x4b0d3d,3);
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
// guest 0x4b0d40
{
Step s(m,0x4b0d40,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0d68;
}
// guest 0x4b0d42
{
Step s(m,0x4b0d42,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0d46
{
Step s(m,0x4b0d46,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d47
{
Step s(m,0x4b0d47,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d48
{
Step s(m,0x4b0d48,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d49
{
Step s(m,0x4b0d49,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0d4d
{
Step s(m,0x4b0d4d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d4e
{
Step s(m,0x4b0d4e,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0d50
{
Step s(m,0x4b0d50,5);
return s.call(0x4b0cc0,0x4b0610,0x4b0d55);
}
L4b0d55:
// guest 0x4b0d55
{
Step s(m,0x4b0d55,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0d57
{
Step s(m,0x4b0d57,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d5b
{
Step s(m,0x4b0d5b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0d5c
{
Step s(m,0x4b0d5c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0d5d
{
Step s(m,0x4b0d5d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0d5f
{
Step s(m,0x4b0d5f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0d63
{
Step s(m,0x4b0d63,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0d64
{
Step s(m,0x4b0d64,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0d65
{
Step s(m,0x4b0d65,3);
return s.ret(8);
}
L4b0d68:
// guest 0x4b0d68
{
Step s(m,0x4b0d68,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d6c
{
Step s(m,0x4b0d6c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0d6d
{
Step s(m,0x4b0d6d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0d6e
{
Step s(m,0x4b0d6e,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b0d72
{
Step s(m,0x4b0d72,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0d74
{
Step s(m,0x4b0d74,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0d75
{
Step s(m,0x4b0d75,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0d76
{
Step s(m,0x4b0d76,3);
return s.ret(8);
}
}
Transfer fn_4b0d80(Machine& m,u32 pc){
switch(pc){
case 0x4b0d80:goto L4b0d80;
case 0x4b0da1:goto L4b0da1;
case 0x4b0e24:goto L4b0e24;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b0d80:
// guest 0x4b0d80
{
Step s(m,0x4b0d80,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d81
{
Step s(m,0x4b0d81,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0d85
{
Step s(m,0x4b0d85,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d86
{
Step s(m,0x4b0d86,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0d8a
{
Step s(m,0x4b0d8a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d8b
{
Step s(m,0x4b0d8b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b0d8d
{
Step s(m,0x4b0d8d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d90
{
Step s(m,0x4b0d90,2);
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
// guest 0x4b0d92
{
Step s(m,0x4b0d92,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0dca;
}
// guest 0x4b0d94
{
Step s(m,0x4b0d94,2);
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
// guest 0x4b0d96
{
Step s(m,0x4b0d96,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0dca;
}
// guest 0x4b0d98
{
Step s(m,0x4b0d98,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0d9b
{
Step s(m,0x4b0d9b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0d9c
{
Step s(m,0x4b0d9c,5);
return s.call(0x4b0d80,0x6ccec0,0x4b0da1);
}
L4b0da1:
// guest 0x4b0da1
{
Step s(m,0x4b0da1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0da4
{
Step s(m,0x4b0da4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0da7
{
Step s(m,0x4b0da7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0daa
{
Step s(m,0x4b0daa,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0db1
{
Step s(m,0x4b0db1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0db3
{
Step s(m,0x4b0db3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0db6
{
Step s(m,0x4b0db6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0db9
{
Step s(m,0x4b0db9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0dbc
{
Step s(m,0x4b0dbc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0dbe
{
Step s(m,0x4b0dbe,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0dc2
{
Step s(m,0x4b0dc2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0dc3
{
Step s(m,0x4b0dc3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0dc4
{
Step s(m,0x4b0dc4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0dc6
{
Step s(m,0x4b0dc6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0dc7
{
Step s(m,0x4b0dc7,3);
return s.ret(12);
}
L4b0dca:
// guest 0x4b0dca
{
Step s(m,0x4b0dca,2);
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
// guest 0x4b0dcc
{
Step s(m,0x4b0dcc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0e28;
}
// guest 0x4b0dce
{
Step s(m,0x4b0dce,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4b0dd0:
// guest 0x4b0dd0
{
Step s(m,0x4b0dd0,4);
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
// guest 0x4b0dd4
{
Step s(m,0x4b0dd4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0dd6
{
Step s(m,0x4b0dd6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e17;
}
// guest 0x4b0dd8
{
Step s(m,0x4b0dd8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0ddb
{
Step s(m,0x4b0ddb,4);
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
// guest 0x4b0ddf
{
Step s(m,0x4b0ddf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0dfc;
}
// guest 0x4b0de1
{
Step s(m,0x4b0de1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0de3
{
Step s(m,0x4b0de3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0de5
{
Step s(m,0x4b0de5,4);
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
// guest 0x4b0de9
{
Step s(m,0x4b0de9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e17;
}
// guest 0x4b0deb
{
Step s(m,0x4b0deb,2);
s.retire();
goto L4b0df0;
}
L4b0df0:
// guest 0x4b0df0
{
Step s(m,0x4b0df0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0df2
{
Step s(m,0x4b0df2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0df4
{
Step s(m,0x4b0df4,4);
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
// guest 0x4b0df8
{
Step s(m,0x4b0df8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0df0;
}
// guest 0x4b0dfa
{
Step s(m,0x4b0dfa,2);
s.retire();
goto L4b0e17;
}
L4b0dfc:
// guest 0x4b0dfc
{
Step s(m,0x4b0dfc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0dff
{
Step s(m,0x4b0dff,4);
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
// guest 0x4b0e03
{
Step s(m,0x4b0e03,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e15;
}
L4b0e05:
// guest 0x4b0e05
{
Step s(m,0x4b0e05,3);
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
// guest 0x4b0e08
{
Step s(m,0x4b0e08,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e15;
}
// guest 0x4b0e0a
{
Step s(m,0x4b0e0a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0e0c
{
Step s(m,0x4b0e0c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e0f
{
Step s(m,0x4b0e0f,4);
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
// guest 0x4b0e13
{
Step s(m,0x4b0e13,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0e05;
}
L4b0e15:
// guest 0x4b0e15
{
Step s(m,0x4b0e15,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L4b0e17:
// guest 0x4b0e17
{
Step s(m,0x4b0e17,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e18
{
Step s(m,0x4b0e18,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0e1c
{
Step s(m,0x4b0e1c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e1d
{
Step s(m,0x4b0e1d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0e1f
{
Step s(m,0x4b0e1f,5);
return s.call(0x4b0d80,0x4b00f0,0x4b0e24);
}
L4b0e24:
// guest 0x4b0e24
{
Step s(m,0x4b0e24,2);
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
// guest 0x4b0e26
{
Step s(m,0x4b0e26,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0dd0;
}
L4b0e28:
// guest 0x4b0e28
{
Step s(m,0x4b0e28,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e2c
{
Step s(m,0x4b0e2c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0e2d
{
Step s(m,0x4b0e2d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0e2f
{
Step s(m,0x4b0e2f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0e30
{
Step s(m,0x4b0e30,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0e31
{
Step s(m,0x4b0e31,3);
return s.ret(12);
}
}
Transfer fn_4b0e40(Machine& m,u32 pc){
switch(pc){
case 0x4b0e40:goto L4b0e40;
case 0x4b0e61:goto L4b0e61;
case 0x4b0ee4:goto L4b0ee4;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b0e40:
// guest 0x4b0e40
{
Step s(m,0x4b0e40,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e41
{
Step s(m,0x4b0e41,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0e45
{
Step s(m,0x4b0e45,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e46
{
Step s(m,0x4b0e46,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0e4a
{
Step s(m,0x4b0e4a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e4b
{
Step s(m,0x4b0e4b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b0e4d
{
Step s(m,0x4b0e4d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e50
{
Step s(m,0x4b0e50,2);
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
// guest 0x4b0e52
{
Step s(m,0x4b0e52,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e8a;
}
// guest 0x4b0e54
{
Step s(m,0x4b0e54,2);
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
// guest 0x4b0e56
{
Step s(m,0x4b0e56,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e8a;
}
// guest 0x4b0e58
{
Step s(m,0x4b0e58,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e5b
{
Step s(m,0x4b0e5b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0e5c
{
Step s(m,0x4b0e5c,5);
return s.call(0x4b0e40,0x592330,0x4b0e61);
}
L4b0e61:
// guest 0x4b0e61
{
Step s(m,0x4b0e61,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e64
{
Step s(m,0x4b0e64,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0e67
{
Step s(m,0x4b0e67,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e6a
{
Step s(m,0x4b0e6a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0e71
{
Step s(m,0x4b0e71,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0e73
{
Step s(m,0x4b0e73,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e76
{
Step s(m,0x4b0e76,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0e79
{
Step s(m,0x4b0e79,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0e7c
{
Step s(m,0x4b0e7c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0e7e
{
Step s(m,0x4b0e7e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e82
{
Step s(m,0x4b0e82,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0e83
{
Step s(m,0x4b0e83,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0e84
{
Step s(m,0x4b0e84,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0e86
{
Step s(m,0x4b0e86,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0e87
{
Step s(m,0x4b0e87,3);
return s.ret(12);
}
L4b0e8a:
// guest 0x4b0e8a
{
Step s(m,0x4b0e8a,2);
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
// guest 0x4b0e8c
{
Step s(m,0x4b0e8c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0ee8;
}
// guest 0x4b0e8e
{
Step s(m,0x4b0e8e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4b0e90:
// guest 0x4b0e90
{
Step s(m,0x4b0e90,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x11u,32);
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
// guest 0x4b0e94
{
Step s(m,0x4b0e94,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0e96
{
Step s(m,0x4b0e96,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ed7;
}
// guest 0x4b0e98
{
Step s(m,0x4b0e98,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0e9b
{
Step s(m,0x4b0e9b,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0e9f
{
Step s(m,0x4b0e9f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ebc;
}
// guest 0x4b0ea1
{
Step s(m,0x4b0ea1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0ea3
{
Step s(m,0x4b0ea3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0ea5
{
Step s(m,0x4b0ea5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0ea9
{
Step s(m,0x4b0ea9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ed7;
}
// guest 0x4b0eab
{
Step s(m,0x4b0eab,2);
s.retire();
goto L4b0eb0;
}
L4b0eb0:
// guest 0x4b0eb0
{
Step s(m,0x4b0eb0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0eb2
{
Step s(m,0x4b0eb2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0eb4
{
Step s(m,0x4b0eb4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0eb8
{
Step s(m,0x4b0eb8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0eb0;
}
// guest 0x4b0eba
{
Step s(m,0x4b0eba,2);
s.retire();
goto L4b0ed7;
}
L4b0ebc:
// guest 0x4b0ebc
{
Step s(m,0x4b0ebc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0ebf
{
Step s(m,0x4b0ebf,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0ec3
{
Step s(m,0x4b0ec3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ed5;
}
L4b0ec5:
// guest 0x4b0ec5
{
Step s(m,0x4b0ec5,3);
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
// guest 0x4b0ec8
{
Step s(m,0x4b0ec8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0ed5;
}
// guest 0x4b0eca
{
Step s(m,0x4b0eca,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b0ecc
{
Step s(m,0x4b0ecc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0ecf
{
Step s(m,0x4b0ecf,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4b0ed3
{
Step s(m,0x4b0ed3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0ec5;
}
L4b0ed5:
// guest 0x4b0ed5
{
Step s(m,0x4b0ed5,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L4b0ed7:
// guest 0x4b0ed7
{
Step s(m,0x4b0ed7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0ed8
{
Step s(m,0x4b0ed8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b0edc
{
Step s(m,0x4b0edc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0edd
{
Step s(m,0x4b0edd,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0edf
{
Step s(m,0x4b0edf,5);
return s.call(0x4b0e40,0x4b0800,0x4b0ee4);
}
L4b0ee4:
// guest 0x4b0ee4
{
Step s(m,0x4b0ee4,2);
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
// guest 0x4b0ee6
{
Step s(m,0x4b0ee6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0e90;
}
L4b0ee8:
// guest 0x4b0ee8
{
Step s(m,0x4b0ee8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0eec
{
Step s(m,0x4b0eec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0eed
{
Step s(m,0x4b0eed,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b0eef
{
Step s(m,0x4b0eef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0ef0
{
Step s(m,0x4b0ef0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0ef1
{
Step s(m,0x4b0ef1,3);
return s.ret(12);
}
}
Transfer fn_4b0f00(Machine& m,u32 pc){
switch(pc){
case 0x4b0f00:goto L4b0f00;
case 0x4b0f24:goto L4b0f24;
case 0x4b0f58:goto L4b0f58;
case 0x4b0f86:goto L4b0f86;
case 0x4b0fa6:goto L4b0fa6;
case 0x4b0fc8:goto L4b0fc8;
case 0x4b0fdd:goto L4b0fdd;
case 0x4b0ffb:goto L4b0ffb;
case 0x4b1022:goto L4b1022;
case 0x4b1037:goto L4b1037;
case 0x4b1050:goto L4b1050;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b0f00:
// guest 0x4b0f00
{
Step s(m,0x4b0f00,3);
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
// guest 0x4b0f03
{
Step s(m,0x4b0f03,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f04
{
Step s(m,0x4b0f04,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f05
{
Step s(m,0x4b0f05,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b0f07
{
Step s(m,0x4b0f07,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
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
// guest 0x4b0f0b
{
Step s(m,0x4b0f0b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0f2e;
}
// guest 0x4b0f0d
{
Step s(m,0x4b0f0d,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0f11
{
Step s(m,0x4b0f11,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0f14
{
Step s(m,0x4b0f14,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f18
{
Step s(m,0x4b0f18,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f19
{
Step s(m,0x4b0f19,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f1a
{
Step s(m,0x4b0f1a,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f1c
{
Step s(m,0x4b0f1c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f1d
{
Step s(m,0x4b0f1d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0f1f
{
Step s(m,0x4b0f1f,5);
return s.call(0x4b0f00,0x4b0610,0x4b0f24);
}
L4b0f24:
// guest 0x4b0f24
{
Step s(m,0x4b0f24,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0f25
{
Step s(m,0x4b0f25,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0f27
{
Step s(m,0x4b0f27,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f28
{
Step s(m,0x4b0f28,3);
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
// guest 0x4b0f2b
{
Step s(m,0x4b0f2b,3);
return s.ret(12);
}
L4b0f2e:
// guest 0x4b0f2e
{
Step s(m,0x4b0f2e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0f31
{
Step s(m,0x4b0f31,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f35
{
Step s(m,0x4b0f35,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f36
{
Step s(m,0x4b0f36,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0f3a
{
Step s(m,0x4b0f3a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(12,4),t1,32));
s.set_flag(516,((s.reg(12,4)^t1^(s.reg(12,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(12,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x4b0f3c
{
Step s(m,0x4b0f3c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f3d
{
Step s(m,0x4b0f3d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0f64;
}
// guest 0x4b0f3f
{
Step s(m,0x4b0f3f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b0f41
{
Step s(m,0x4b0f41,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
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
// guest 0x4b0f44
{
Step s(m,0x4b0f44,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1043;
}
// guest 0x4b0f4a
{
Step s(m,0x4b0f4a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f4b
{
Step s(m,0x4b0f4b,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f4f
{
Step s(m,0x4b0f4f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f50
{
Step s(m,0x4b0f50,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f52
{
Step s(m,0x4b0f52,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f53
{
Step s(m,0x4b0f53,5);
return s.call(0x4b0f00,0x4b0610,0x4b0f58);
}
L4b0f58:
// guest 0x4b0f58
{
Step s(m,0x4b0f58,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0f59
{
Step s(m,0x4b0f59,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0f5a
{
Step s(m,0x4b0f5a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0f5b
{
Step s(m,0x4b0f5b,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0f5d
{
Step s(m,0x4b0f5d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f5e
{
Step s(m,0x4b0f5e,3);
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
// guest 0x4b0f61
{
Step s(m,0x4b0f61,3);
return s.ret(12);
}
L4b0f64:
// guest 0x4b0f64
{
Step s(m,0x4b0f64,2);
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
// guest 0x4b0f66
{
Step s(m,0x4b0f66,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0f92;
}
// guest 0x4b0f68
{
Step s(m,0x4b0f68,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0f6b
{
Step s(m,0x4b0f6b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b0f6e
{
Step s(m,0x4b0f6e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
// guest 0x4b0f70
{
Step s(m,0x4b0f70,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1043;
}
// guest 0x4b0f76
{
Step s(m,0x4b0f76,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f77
{
Step s(m,0x4b0f77,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f7b
{
Step s(m,0x4b0f7b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f7c
{
Step s(m,0x4b0f7c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f7e
{
Step s(m,0x4b0f7e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0f7f
{
Step s(m,0x4b0f7f,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0f81
{
Step s(m,0x4b0f81,5);
return s.call(0x4b0f00,0x4b0610,0x4b0f86);
}
L4b0f86:
// guest 0x4b0f86
{
Step s(m,0x4b0f86,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0f87
{
Step s(m,0x4b0f87,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0f88
{
Step s(m,0x4b0f88,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0f89
{
Step s(m,0x4b0f89,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0f8b
{
Step s(m,0x4b0f8b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0f8c
{
Step s(m,0x4b0f8c,3);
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
// guest 0x4b0f8f
{
Step s(m,0x4b0f8f,3);
return s.ret(12);
}
L4b0f92:
// guest 0x4b0f92
{
Step s(m,0x4b0f92,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(20,4,t0);
s.retire();
}
// guest 0x4b0f94
{
Step s(m,0x4b0f94,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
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
// guest 0x4b0f97
{
Step s(m,0x4b0f97,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0fec;
}
// guest 0x4b0f99
{
Step s(m,0x4b0f99,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0f9d
{
Step s(m,0x4b0f9d,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0fa1
{
Step s(m,0x4b0fa1,5);
return s.call(0x4b0f00,0x6a3da0,0x4b0fa6);
}
L4b0fa6:
// guest 0x4b0fa6
{
Step s(m,0x4b0fa6,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0faa
{
Step s(m,0x4b0faa,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x4b0fad
{
Step s(m,0x4b0fad,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b0fe9;
}
// guest 0x4b0faf
{
Step s(m,0x4b0faf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b0fb2
{
Step s(m,0x4b0fb2,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x15u,32);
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
// guest 0x4b0fb6
{
Step s(m,0x4b0fb6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fb7
{
Step s(m,0x4b0fb7,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0fbb
{
Step s(m,0x4b0fbb,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b0fbd
{
Step s(m,0x4b0fbd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b0fd4;
}
// guest 0x4b0fbf
{
Step s(m,0x4b0fbf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fc0
{
Step s(m,0x4b0fc0,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fc2
{
Step s(m,0x4b0fc2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fc3
{
Step s(m,0x4b0fc3,5);
return s.call(0x4b0f00,0x4b0610,0x4b0fc8);
}
L4b0fc8:
// guest 0x4b0fc8
{
Step s(m,0x4b0fc8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0fc9
{
Step s(m,0x4b0fc9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0fca
{
Step s(m,0x4b0fca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0fcb
{
Step s(m,0x4b0fcb,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0fcd
{
Step s(m,0x4b0fcd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0fce
{
Step s(m,0x4b0fce,3);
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
// guest 0x4b0fd1
{
Step s(m,0x4b0fd1,3);
return s.ret(12);
}
L4b0fd4:
// guest 0x4b0fd4
{
Step s(m,0x4b0fd4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fd5
{
Step s(m,0x4b0fd5,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fd7
{
Step s(m,0x4b0fd7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b0fd8
{
Step s(m,0x4b0fd8,5);
return s.call(0x4b0f00,0x4b0610,0x4b0fdd);
}
L4b0fdd:
// guest 0x4b0fdd
{
Step s(m,0x4b0fdd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b0fde
{
Step s(m,0x4b0fde,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b0fdf
{
Step s(m,0x4b0fdf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b0fe0
{
Step s(m,0x4b0fe0,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b0fe2
{
Step s(m,0x4b0fe2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b0fe3
{
Step s(m,0x4b0fe3,3);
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
// guest 0x4b0fe6
{
Step s(m,0x4b0fe6,3);
return s.ret(12);
}
L4b0fe9:
// guest 0x4b0fe9
{
Step s(m,0x4b0fe9,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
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
L4b0fec:
// guest 0x4b0fec
{
Step s(m,0x4b0fec,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1043;
}
// guest 0x4b0fee
{
Step s(m,0x4b0fee,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b0ff2
{
Step s(m,0x4b0ff2,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b0ff6
{
Step s(m,0x4b0ff6,5);
return s.call(0x4b0f00,0x6a3230,0x4b0ffb);
}
L4b0ffb:
// guest 0x4b0ffb
{
Step s(m,0x4b0ffb,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b0fff
{
Step s(m,0x4b0fff,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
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
// guest 0x4b1002
{
Step s(m,0x4b1002,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b1009;
}
// guest 0x4b1004
{
Step s(m,0x4b1004,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(20,4),t2,32));
s.set_flag(516,((s.reg(20,4)^t2^(s.reg(20,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(20,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4b1007
{
Step s(m,0x4b1007,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1043;
}
L4b1009:
// guest 0x4b1009
{
Step s(m,0x4b1009,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b100c
{
Step s(m,0x4b100c,4);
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
// guest 0x4b1010
{
Step s(m,0x4b1010,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1011
{
Step s(m,0x4b1011,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1015
{
Step s(m,0x4b1015,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b1017
{
Step s(m,0x4b1017,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b102e;
}
// guest 0x4b1019
{
Step s(m,0x4b1019,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b101a
{
Step s(m,0x4b101a,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b101c
{
Step s(m,0x4b101c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b101d
{
Step s(m,0x4b101d,5);
return s.call(0x4b0f00,0x4b0610,0x4b1022);
}
L4b1022:
// guest 0x4b1022
{
Step s(m,0x4b1022,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b1023
{
Step s(m,0x4b1023,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1024
{
Step s(m,0x4b1024,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1025
{
Step s(m,0x4b1025,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b1027
{
Step s(m,0x4b1027,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1028
{
Step s(m,0x4b1028,3);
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
// guest 0x4b102b
{
Step s(m,0x4b102b,3);
return s.ret(12);
}
L4b102e:
// guest 0x4b102e
{
Step s(m,0x4b102e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b102f
{
Step s(m,0x4b102f,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1031
{
Step s(m,0x4b1031,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1032
{
Step s(m,0x4b1032,5);
return s.call(0x4b0f00,0x4b0610,0x4b1037);
}
L4b1037:
// guest 0x4b1037
{
Step s(m,0x4b1037,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b1038
{
Step s(m,0x4b1038,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1039
{
Step s(m,0x4b1039,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b103a
{
Step s(m,0x4b103a,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4b103c
{
Step s(m,0x4b103c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b103d
{
Step s(m,0x4b103d,3);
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
// guest 0x4b1040
{
Step s(m,0x4b1040,3);
return s.ret(12);
}
L4b1043:
// guest 0x4b1043
{
Step s(m,0x4b1043,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1044
{
Step s(m,0x4b1044,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b1048
{
Step s(m,0x4b1048,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1049
{
Step s(m,0x4b1049,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b104b
{
Step s(m,0x4b104b,5);
return s.call(0x4b0f00,0x4b0cc0,0x4b1050);
}
L4b1050:
// guest 0x4b1050
{
Step s(m,0x4b1050,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b1052
{
Step s(m,0x4b1052,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1056
{
Step s(m,0x4b1056,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b1057
{
Step s(m,0x4b1057,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1058
{
Step s(m,0x4b1058,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1059
{
Step s(m,0x4b1059,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b105b
{
Step s(m,0x4b105b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b105c
{
Step s(m,0x4b105c,3);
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
// guest 0x4b105f
{
Step s(m,0x4b105f,3);
return s.ret(12);
}
}
Transfer fn_4b1130(Machine& m,u32 pc){
switch(pc){
case 0x4b1130:goto L4b1130;
case 0x4b1186:goto L4b1186;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1130:
// guest 0x4b1130
{
Step s(m,0x4b1130,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b1133
{
Step s(m,0x4b1133,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1136
{
Step s(m,0x4b1136,3);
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
// guest 0x4b1139
{
Step s(m,0x4b1139,4);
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
// guest 0x4b113d
{
Step s(m,0x4b113d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b113e
{
Step s(m,0x4b113e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1142
{
Step s(m,0x4b1142,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b115c;
}
// guest 0x4b1144
{
Step s(m,0x4b1144,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1145
{
Step s(m,0x4b1145,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(28,4,t0);
s.retire();
}
L4b1147:
// guest 0x4b1147
{
Step s(m,0x4b1147,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x4b114a
{
Step s(m,0x4b114a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1151;
}
// guest 0x4b114c
{
Step s(m,0x4b114c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b114f
{
Step s(m,0x4b114f,2);
s.retire();
goto L4b1155;
}
L4b1151:
// guest 0x4b1151
{
Step s(m,0x4b1151,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x4b1153
{
Step s(m,0x4b1153,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
L4b1155:
// guest 0x4b1155
{
Step s(m,0x4b1155,4);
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
// guest 0x4b1159
{
Step s(m,0x4b1159,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b1147;
}
// guest 0x4b115b
{
Step s(m,0x4b115b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L4b115c:
// guest 0x4b115c
{
Step s(m,0x4b115c,3);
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
// guest 0x4b115f
{
Step s(m,0x4b115f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b1168;
}
// guest 0x4b1161
{
Step s(m,0x4b1161,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b1163
{
Step s(m,0x4b1163,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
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
// guest 0x4b1166
{
Step s(m,0x4b1166,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1192;
}
L4b1168:
// guest 0x4b1168
{
Step s(m,0x4b1168,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b116a
{
Step s(m,0x4b116a,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b116e
{
Step s(m,0x4b116e,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b1172
{
Step s(m,0x4b1172,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1173
{
Step s(m,0x4b1173,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1174
{
Step s(m,0x4b1174,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b1178
{
Step s(m,0x4b1178,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1179
{
Step s(m,0x4b1179,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1181
{
Step s(m,0x4b1181,5);
return s.call(0x4b1130,0x4b0f00,0x4b1186);
}
L4b1186:
// guest 0x4b1186
{
Step s(m,0x4b1186,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b1188
{
Step s(m,0x4b1188,3);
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
// guest 0x4b118b
{
Step s(m,0x4b118b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b118c
{
Step s(m,0x4b118c,3);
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
// guest 0x4b118f
{
Step s(m,0x4b118f,3);
return s.ret(4);
}
L4b1192:
// guest 0x4b1192
{
Step s(m,0x4b1192,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b1195
{
Step s(m,0x4b1195,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1196
{
Step s(m,0x4b1196,3);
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
// guest 0x4b1199
{
Step s(m,0x4b1199,3);
return s.ret(4);
}
}
Transfer fn_4b13f0(Machine& m,u32 pc){
switch(pc){
case 0x4b13f0:goto L4b13f0;
case 0x4b1407:goto L4b1407;
case 0x4b1410:goto L4b1410;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b13f0:
// guest 0x4b13f0
{
Step s(m,0x4b13f0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b13f1
{
Step s(m,0x4b13f1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b13f2
{
Step s(m,0x4b13f2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b13f4
{
Step s(m,0x4b13f4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b13f7
{
Step s(m,0x4b13f7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b13f9
{
Step s(m,0x4b13f9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b13fa
{
Step s(m,0x4b13fa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b13fb
{
Step s(m,0x4b13fb,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b13ff
{
Step s(m,0x4b13ff,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1400
{
Step s(m,0x4b1400,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b1402
{
Step s(m,0x4b1402,5);
return s.call(0x4b13f0,0x4b0d80,0x4b1407);
}
L4b1407:
// guest 0x4b1407
{
Step s(m,0x4b1407,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b140a
{
Step s(m,0x4b140a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b140b
{
Step s(m,0x4b140b,5);
return s.call(0x4b13f0,0x694fc6,0x4b1410);
}
L4b1410:
// guest 0x4b1410
{
Step s(m,0x4b1410,3);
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
// guest 0x4b1413
{
Step s(m,0x4b1413,2);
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
// guest 0x4b1415
{
Step s(m,0x4b1415,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1418
{
Step s(m,0x4b1418,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b141b
{
Step s(m,0x4b141b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b141c
{
Step s(m,0x4b141c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b141d
{
Step s(m,0x4b141d,1);
return s.ret(0);
}
}
Transfer fn_4b1420(Machine& m,u32 pc){
switch(pc){
case 0x4b1420:goto L4b1420;
case 0x4b1437:goto L4b1437;
case 0x4b1440:goto L4b1440;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1420:
// guest 0x4b1420
{
Step s(m,0x4b1420,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1421
{
Step s(m,0x4b1421,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1422
{
Step s(m,0x4b1422,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b1424
{
Step s(m,0x4b1424,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1427
{
Step s(m,0x4b1427,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b1429
{
Step s(m,0x4b1429,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b142a
{
Step s(m,0x4b142a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b142b
{
Step s(m,0x4b142b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b142f
{
Step s(m,0x4b142f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1430
{
Step s(m,0x4b1430,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b1432
{
Step s(m,0x4b1432,5);
return s.call(0x4b1420,0x4b0e40,0x4b1437);
}
L4b1437:
// guest 0x4b1437
{
Step s(m,0x4b1437,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b143a
{
Step s(m,0x4b143a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b143b
{
Step s(m,0x4b143b,5);
return s.call(0x4b1420,0x694fc6,0x4b1440);
}
L4b1440:
// guest 0x4b1440
{
Step s(m,0x4b1440,3);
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
// guest 0x4b1443
{
Step s(m,0x4b1443,2);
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
// guest 0x4b1445
{
Step s(m,0x4b1445,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1448
{
Step s(m,0x4b1448,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b144b
{
Step s(m,0x4b144b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b144c
{
Step s(m,0x4b144c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b144d
{
Step s(m,0x4b144d,1);
return s.ret(0);
}
}
Transfer fn_4b1570(Machine& m,u32 pc){
switch(pc){
case 0x4b1570:goto L4b1570;
case 0x4b15ae:goto L4b15ae;
case 0x4b15d4:goto L4b15d4;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1570:
// guest 0x4b1570
{
Step s(m,0x4b1570,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b1573
{
Step s(m,0x4b1573,2);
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
// guest 0x4b1575
{
Step s(m,0x4b1575,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b157b;
}
// guest 0x4b1577
{
Step s(m,0x4b1577,2);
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
// guest 0x4b1579
{
Step s(m,0x4b1579,2);
s.retire();
goto L4b1583;
}
L4b157b:
// guest 0x4b157b
{
Step s(m,0x4b157b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b157e
{
Step s(m,0x4b157e,2);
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
// guest 0x4b1580
{
Step s(m,0x4b1580,3);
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
L4b1583:
// guest 0x4b1583
{
Step s(m,0x4b1583,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1584
{
Step s(m,0x4b1584,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1588
{
Step s(m,0x4b1588,2);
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
// guest 0x4b158a
{
Step s(m,0x4b158a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b158b
{
Step s(m,0x4b158b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b15b3;
}
// guest 0x4b158d
{
Step s(m,0x4b158d,2);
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
// guest 0x4b158f
{
Step s(m,0x4b158f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1595;
}
// guest 0x4b1591
{
Step s(m,0x4b1591,2);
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
// guest 0x4b1593
{
Step s(m,0x4b1593,2);
s.retire();
goto L4b159d;
}
L4b1595:
// guest 0x4b1595
{
Step s(m,0x4b1595,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1598
{
Step s(m,0x4b1598,2);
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
// guest 0x4b159a
{
Step s(m,0x4b159a,3);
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
L4b159d:
// guest 0x4b159d
{
Step s(m,0x4b159d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b15a0
{
Step s(m,0x4b15a0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x4b15a4
{
Step s(m,0x4b15a4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15a5
{
Step s(m,0x4b15a5,2);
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
// guest 0x4b15a7
{
Step s(m,0x4b15a7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15a8
{
Step s(m,0x4b15a8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15a9
{
Step s(m,0x4b15a9,5);
return s.call(0x4b1570,0x4b11a0,0x4b15ae);
}
L4b15ae:
// guest 0x4b15ae
{
Step s(m,0x4b15ae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b15af
{
Step s(m,0x4b15af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b15b0
{
Step s(m,0x4b15b0,3);
return s.ret(8);
}
L4b15b3:
// guest 0x4b15b3
{
Step s(m,0x4b15b3,2);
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
// guest 0x4b15b5
{
Step s(m,0x4b15b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b15d4;
}
// guest 0x4b15b7
{
Step s(m,0x4b15b7,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b15ba
{
Step s(m,0x4b15ba,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x4b15bc
{
Step s(m,0x4b15bc,2);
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
// guest 0x4b15be
{
Step s(m,0x4b15be,3);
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
// guest 0x4b15c1
{
Step s(m,0x4b15c1,2);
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
// guest 0x4b15c3
{
Step s(m,0x4b15c3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b15d4;
}
// guest 0x4b15c5
{
Step s(m,0x4b15c5,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b15c8
{
Step s(m,0x4b15c8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15c9
{
Step s(m,0x4b15c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15ca
{
Step s(m,0x4b15ca,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b15ce
{
Step s(m,0x4b15ce,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b15cf
{
Step s(m,0x4b15cf,5);
return s.call(0x4b1570,0x80b670,0x4b15d4);
}
L4b15d4:
// guest 0x4b15d4
{
Step s(m,0x4b15d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b15d5
{
Step s(m,0x4b15d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b15d6
{
Step s(m,0x4b15d6,3);
return s.ret(8);
}
}
Transfer fn_4b1e90(Machine& m,u32 pc){
switch(pc){
case 0x4b1e90:goto L4b1e90;
case 0x4b1eb1:goto L4b1eb1;
case 0x4b1ebd:goto L4b1ebd;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1e90:
// guest 0x4b1e90
{
Step s(m,0x4b1e90,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1e91
{
Step s(m,0x4b1e91,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1e95
{
Step s(m,0x4b1e95,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1e96
{
Step s(m,0x4b1e96,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1e9a
{
Step s(m,0x4b1e9a,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x4b1e9c
{
Step s(m,0x4b1e9c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b1edf;
}
// guest 0x4b1e9e
{
Step s(m,0x4b1e9e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1e9f
{
Step s(m,0x4b1e9f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L4b1ea3:
// guest 0x4b1ea3
{
Step s(m,0x4b1ea3,3);
s.set_flag(512,less(s.reg(24,4),0x28u,32));
s.set_flag(516,((s.reg(24,4)^0x28u^(s.reg(24,4)-0x28u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x28u,32));
s.put(24,4,sub(s.reg(24,4),0x28u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b1ea6
{
Step s(m,0x4b1ea6,3);
s.set_flag(512,less(s.reg(28,4),0x28u,32));
s.set_flag(516,((s.reg(28,4)^0x28u^(s.reg(28,4)-0x28u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x28u,32));
s.put(28,4,sub(s.reg(28,4),0x28u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b1ea9
{
Step s(m,0x4b1ea9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1eaa
{
Step s(m,0x4b1eaa,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b1eac
{
Step s(m,0x4b1eac,5);
return s.call(0x4b1e90,0x6257f0,0x4b1eb1);
}
L4b1eb1:
// guest 0x4b1eb1
{
Step s(m,0x4b1eb1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b1eb4
{
Step s(m,0x4b1eb4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1eb5
{
Step s(m,0x4b1eb5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b1eb8
{
Step s(m,0x4b1eb8,5);
return s.call(0x4b1e90,0x6257f0,0x4b1ebd);
}
L4b1ebd:
// guest 0x4b1ebd
{
Step s(m,0x4b1ebd,2);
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
// guest 0x4b1ebf
{
Step s(m,0x4b1ebf,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b1ec2
{
Step s(m,0x4b1ec2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1ec5
{
Step s(m,0x4b1ec5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b1ec8
{
Step s(m,0x4b1ec8,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1ecb
{
Step s(m,0x4b1ecb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1ece
{
Step s(m,0x4b1ece,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1ed1
{
Step s(m,0x4b1ed1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b1ed4
{
Step s(m,0x4b1ed4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1ed7
{
Step s(m,0x4b1ed7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1ea3;
}
// guest 0x4b1ed9
{
Step s(m,0x4b1ed9,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x4b1edb
{
Step s(m,0x4b1edb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1edc
{
Step s(m,0x4b1edc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1edd
{
Step s(m,0x4b1edd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1ede
{
Step s(m,0x4b1ede,1);
return s.ret(0);
}
L4b1edf:
// guest 0x4b1edf
{
Step s(m,0x4b1edf,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1ee3
{
Step s(m,0x4b1ee3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1ee4
{
Step s(m,0x4b1ee4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b1ee5
{
Step s(m,0x4b1ee5,1);
return s.ret(0);
}
}
Transfer fn_4b1f80(Machine& m,u32 pc){
switch(pc){
case 0x4b1f80:goto L4b1f80;
case 0x4b1f9f:goto L4b1f9f;
case 0x4b1fa8:goto L4b1fa8;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1f80:
// guest 0x4b1f80
{
Step s(m,0x4b1f80,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1f81
{
Step s(m,0x4b1f81,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4b1f85
{
Step s(m,0x4b1f85,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1f86
{
Step s(m,0x4b1f86,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1f8a
{
Step s(m,0x4b1f8a,2);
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
// guest 0x4b1f8c
{
Step s(m,0x4b1f8c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b1fc9;
}
// guest 0x4b1f8e
{
Step s(m,0x4b1f8e,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1f8f
{
Step s(m,0x4b1f8f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1f90
{
Step s(m,0x4b1f90,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1f94
{
Step s(m,0x4b1f94,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
s.put(12,4,t0);
s.retire();
}
L4b1f97:
// guest 0x4b1f97
{
Step s(m,0x4b1f97,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1f98
{
Step s(m,0x4b1f98,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b1f9a
{
Step s(m,0x4b1f9a,5);
return s.call(0x4b1f80,0x6257f0,0x4b1f9f);
}
L4b1f9f:
// guest 0x4b1f9f
{
Step s(m,0x4b1f9f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1fa0
{
Step s(m,0x4b1fa0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b1fa3
{
Step s(m,0x4b1fa3,5);
return s.call(0x4b1f80,0x6257f0,0x4b1fa8);
}
L4b1fa8:
// guest 0x4b1fa8
{
Step s(m,0x4b1fa8,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1fab
{
Step s(m,0x4b1fab,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fae
{
Step s(m,0x4b1fae,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b1fb1
{
Step s(m,0x4b1fb1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fb4
{
Step s(m,0x4b1fb4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b1fb7
{
Step s(m,0x4b1fb7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fba
{
Step s(m,0x4b1fba,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b1fbd
{
Step s(m,0x4b1fbd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fc0
{
Step s(m,0x4b1fc0,3);
s.set_flag(512,carry(s.reg(24,4),0x28u,32));
s.set_flag(516,((s.reg(24,4)^0x28u^(s.reg(24,4)+0x28u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x28u,32));
s.put(24,4,add(s.reg(24,4),0x28u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b1fc3
{
Step s(m,0x4b1fc3,2);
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
// guest 0x4b1fc5
{
Step s(m,0x4b1fc5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1f97;
}
// guest 0x4b1fc7
{
Step s(m,0x4b1fc7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1fc8
{
Step s(m,0x4b1fc8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L4b1fc9:
// guest 0x4b1fc9
{
Step s(m,0x4b1fc9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1fca
{
Step s(m,0x4b1fca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b1fcb
{
Step s(m,0x4b1fcb,1);
return s.ret(0);
}
}
Transfer fn_4b1fd0(Machine& m,u32 pc){
switch(pc){
case 0x4b1fd0:goto L4b1fd0;
case 0x4b1ffb:goto L4b1ffb;
case 0x4b2002:goto L4b2002;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b1fd0:
// guest 0x4b1fd0
{
Step s(m,0x4b1fd0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1fd1
{
Step s(m,0x4b1fd1,2);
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
// guest 0x4b1fd3
{
Step s(m,0x4b1fd3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1fd4
{
Step s(m,0x4b1fd4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1fd8
{
Step s(m,0x4b1fd8,2);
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
// guest 0x4b1fda
{
Step s(m,0x4b1fda,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b1fdc
{
Step s(m,0x4b1fdc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fdf
{
Step s(m,0x4b1fdf,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fe2
{
Step s(m,0x4b1fe2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b1fe5
{
Step s(m,0x4b1fe5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1fee;
}
// guest 0x4b1fe7
{
Step s(m,0x4b1fe7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b1fe8
{
Step s(m,0x4b1fe8,2);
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
// guest 0x4b1fea
{
Step s(m,0x4b1fea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b1feb
{
Step s(m,0x4b1feb,3);
return s.ret(4);
}
L4b1fee:
// guest 0x4b1fee
{
Step s(m,0x4b1fee,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x3fffffffu,32));
s.set_flag(516,((t0^0x3fffffffu^(t0-0x3fffffffu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3fffffffu,32));
[[maybe_unused]] const Word t3=sub(t0,0x3fffffffu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4b1ff4
{
Step s(m,0x4b1ff4,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b1ffb;
}
// guest 0x4b1ff6
{
Step s(m,0x4b1ff6,5);
return s.call(0x4b1fd0,0x4b1ef0,0x4b1ffb);
}
L4b1ffb:
// guest 0x4b1ffb
{
Step s(m,0x4b1ffb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1ffc
{
Step s(m,0x4b1ffc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b1ffd
{
Step s(m,0x4b1ffd,5);
return s.call(0x4b1fd0,0x7b2480,0x4b2002);
}
L4b2002:
// guest 0x4b2002
{
Step s(m,0x4b2002,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2005
{
Step s(m,0x4b2005,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2008
{
Step s(m,0x4b2008,3);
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
// guest 0x4b200b
{
Step s(m,0x4b200b,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b200e
{
Step s(m,0x4b200e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2011
{
Step s(m,0x4b2011,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2012
{
Step s(m,0x4b2012,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4b2014
{
Step s(m,0x4b2014,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b2015
{
Step s(m,0x4b2015,3);
return s.ret(4);
}
}
Transfer fn_4b2020(Machine& m,u32 pc){
switch(pc){
case 0x4b2020:goto L4b2020;
case 0x4b204b:goto L4b204b;
case 0x4b2052:goto L4b2052;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b2020:
// guest 0x4b2020
{
Step s(m,0x4b2020,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2021
{
Step s(m,0x4b2021,2);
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
// guest 0x4b2023
{
Step s(m,0x4b2023,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2024
{
Step s(m,0x4b2024,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2028
{
Step s(m,0x4b2028,2);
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
// guest 0x4b202a
{
Step s(m,0x4b202a,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b202c
{
Step s(m,0x4b202c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b202f
{
Step s(m,0x4b202f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2032
{
Step s(m,0x4b2032,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2035
{
Step s(m,0x4b2035,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b203e;
}
// guest 0x4b2037
{
Step s(m,0x4b2037,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2038
{
Step s(m,0x4b2038,2);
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
// guest 0x4b203a
{
Step s(m,0x4b203a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b203b
{
Step s(m,0x4b203b,3);
return s.ret(4);
}
L4b203e:
// guest 0x4b203e
{
Step s(m,0x4b203e,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0xcccccccu,32));
s.set_flag(516,((t0^0xcccccccu^(t0-0xcccccccu))>>4)&1);
s.set_flag(523,sborrow(t0,0xcccccccu,32));
[[maybe_unused]] const Word t3=sub(t0,0xcccccccu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4b2044
{
Step s(m,0x4b2044,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b204b;
}
// guest 0x4b2046
{
Step s(m,0x4b2046,5);
return s.call(0x4b2020,0x4b1dd0,0x4b204b);
}
L4b204b:
// guest 0x4b204b
{
Step s(m,0x4b204b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b204c
{
Step s(m,0x4b204c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b204d
{
Step s(m,0x4b204d,5);
return s.call(0x4b2020,0x5de800,0x4b2052);
}
L4b2052:
// guest 0x4b2052
{
Step s(m,0x4b2052,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2055
{
Step s(m,0x4b2055,3);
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
// guest 0x4b2058
{
Step s(m,0x4b2058,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b205b
{
Step s(m,0x4b205b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b205e
{
Step s(m,0x4b205e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2061
{
Step s(m,0x4b2061,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2062
{
Step s(m,0x4b2062,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2065
{
Step s(m,0x4b2065,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4b2067
{
Step s(m,0x4b2067,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b2068
{
Step s(m,0x4b2068,3);
return s.ret(4);
}
}
Transfer fn_4b2070(Machine& m,u32 pc){
switch(pc){
case 0x4b2070:goto L4b2070;
case 0x4b2097:goto L4b2097;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b2070:
// guest 0x4b2070
{
Step s(m,0x4b2070,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2071
{
Step s(m,0x4b2071,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2075
{
Step s(m,0x4b2075,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b2079
{
Step s(m,0x4b2079,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x4b207d
{
Step s(m,0x4b207d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b2080
{
Step s(m,0x4b2080,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2081
{
Step s(m,0x4b2081,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b2085
{
Step s(m,0x4b2085,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2086
{
Step s(m,0x4b2086,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b208a
{
Step s(m,0x4b208a,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b208b
{
Step s(m,0x4b208b,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b208f
{
Step s(m,0x4b208f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2090
{
Step s(m,0x4b2090,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2091
{
Step s(m,0x4b2091,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2092
{
Step s(m,0x4b2092,5);
return s.call(0x4b2070,0x4b1e90,0x4b2097);
}
L4b2097:
// guest 0x4b2097
{
Step s(m,0x4b2097,3);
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
// guest 0x4b209a
{
Step s(m,0x4b209a,1);
return s.ret(0);
}
}
Transfer fn_4b28a0(Machine& m,u32 pc){
switch(pc){
case 0x4b28a0:goto L4b28a0;
case 0x4b28f0:goto L4b28f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b28a0:
// guest 0x4b28a0
{
Step s(m,0x4b28a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28a1
{
Step s(m,0x4b28a1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b28a5
{
Step s(m,0x4b28a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28a6
{
Step s(m,0x4b28a6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28a7
{
Step s(m,0x4b28a7,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b28a9
{
Step s(m,0x4b28a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b28ac
{
Step s(m,0x4b28ac,2);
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
// guest 0x4b28ae
{
Step s(m,0x4b28ae,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b28c8;
}
// guest 0x4b28b0
{
Step s(m,0x4b28b0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b28b3
{
Step s(m,0x4b28b3,2);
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
// guest 0x4b28b5
{
Step s(m,0x4b28b5,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b28ba
{
Step s(m,0x4b28ba,2);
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
// guest 0x4b28bc
{
Step s(m,0x4b28bc,3);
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
// guest 0x4b28bf
{
Step s(m,0x4b28bf,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4b28c1
{
Step s(m,0x4b28c1,3);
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
// guest 0x4b28c4
{
Step s(m,0x4b28c4,2);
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
// guest 0x4b28c6
{
Step s(m,0x4b28c6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b28cc;
}
L4b28c8:
// guest 0x4b28c8
{
Step s(m,0x4b28c8,2);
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
// guest 0x4b28ca
{
Step s(m,0x4b28ca,2);
s.retire();
goto L4b28e1;
}
L4b28cc:
// guest 0x4b28cc
{
Step s(m,0x4b28cc,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x4b28ce
{
Step s(m,0x4b28ce,2);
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
// guest 0x4b28d0
{
Step s(m,0x4b28d0,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b28d5
{
Step s(m,0x4b28d5,2);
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
// guest 0x4b28d7
{
Step s(m,0x4b28d7,3);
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
// guest 0x4b28da
{
Step s(m,0x4b28da,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x4b28dc
{
Step s(m,0x4b28dc,3);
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
// guest 0x4b28df
{
Step s(m,0x4b28df,2);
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
L4b28e1:
// guest 0x4b28e1
{
Step s(m,0x4b28e1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b28e5
{
Step s(m,0x4b28e5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28e6
{
Step s(m,0x4b28e6,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28e8
{
Step s(m,0x4b28e8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b28e9
{
Step s(m,0x4b28e9,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b28eb
{
Step s(m,0x4b28eb,5);
return s.call(0x4b28a0,0x4b2320,0x4b28f0);
}
L4b28f0:
// guest 0x4b28f0
{
Step s(m,0x4b28f0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b28f3
{
Step s(m,0x4b28f3,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b28f6
{
Step s(m,0x4b28f6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b28f7
{
Step s(m,0x4b28f7,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b28fa
{
Step s(m,0x4b28fa,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b28fe
{
Step s(m,0x4b28fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b28ff
{
Step s(m,0x4b28ff,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b2901
{
Step s(m,0x4b2901,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b2902
{
Step s(m,0x4b2902,3);
return s.ret(12);
}
}
Transfer fn_4b2910(Machine& m,u32 pc){
switch(pc){
case 0x4b2910:goto L4b2910;
case 0x4b2960:goto L4b2960;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b2910:
// guest 0x4b2910
{
Step s(m,0x4b2910,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2911
{
Step s(m,0x4b2911,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b2915
{
Step s(m,0x4b2915,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2916
{
Step s(m,0x4b2916,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2917
{
Step s(m,0x4b2917,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b2919
{
Step s(m,0x4b2919,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b291c
{
Step s(m,0x4b291c,2);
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
// guest 0x4b291e
{
Step s(m,0x4b291e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b2938;
}
// guest 0x4b2920
{
Step s(m,0x4b2920,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2923
{
Step s(m,0x4b2923,2);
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
// guest 0x4b2925
{
Step s(m,0x4b2925,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b292a
{
Step s(m,0x4b292a,2);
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
// guest 0x4b292c
{
Step s(m,0x4b292c,3);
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
// guest 0x4b292f
{
Step s(m,0x4b292f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4b2931
{
Step s(m,0x4b2931,3);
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
// guest 0x4b2934
{
Step s(m,0x4b2934,2);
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
// guest 0x4b2936
{
Step s(m,0x4b2936,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b293c;
}
L4b2938:
// guest 0x4b2938
{
Step s(m,0x4b2938,2);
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
// guest 0x4b293a
{
Step s(m,0x4b293a,2);
s.retire();
goto L4b2951;
}
L4b293c:
// guest 0x4b293c
{
Step s(m,0x4b293c,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x4b293e
{
Step s(m,0x4b293e,2);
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
// guest 0x4b2940
{
Step s(m,0x4b2940,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b2945
{
Step s(m,0x4b2945,2);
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
// guest 0x4b2947
{
Step s(m,0x4b2947,3);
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
// guest 0x4b294a
{
Step s(m,0x4b294a,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x4b294c
{
Step s(m,0x4b294c,3);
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
// guest 0x4b294f
{
Step s(m,0x4b294f,2);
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
L4b2951:
// guest 0x4b2951
{
Step s(m,0x4b2951,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2955
{
Step s(m,0x4b2955,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2956
{
Step s(m,0x4b2956,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2958
{
Step s(m,0x4b2958,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2959
{
Step s(m,0x4b2959,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b295b
{
Step s(m,0x4b295b,5);
return s.call(0x4b2910,0x4b25e0,0x4b2960);
}
L4b2960:
// guest 0x4b2960
{
Step s(m,0x4b2960,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b2963
{
Step s(m,0x4b2963,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b2966
{
Step s(m,0x4b2966,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2967
{
Step s(m,0x4b2967,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b296a
{
Step s(m,0x4b296a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b296e
{
Step s(m,0x4b296e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b296f
{
Step s(m,0x4b296f,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b2971
{
Step s(m,0x4b2971,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b2972
{
Step s(m,0x4b2972,3);
return s.ret(12);
}
}
Transfer fn_4b2980(Machine& m,u32 pc){
switch(pc){
case 0x4b2980:goto L4b2980;
case 0x4b29e4:goto L4b29e4;
case 0x4b2a08:goto L4b2a08;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b2980:
// guest 0x4b2980
{
Step s(m,0x4b2980,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2981
{
Step s(m,0x4b2981,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2982
{
Step s(m,0x4b2982,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b2984
{
Step s(m,0x4b2984,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2985
{
Step s(m,0x4b2985,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2988
{
Step s(m,0x4b2988,2);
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
// guest 0x4b298a
{
Step s(m,0x4b298a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b2990;
}
// guest 0x4b298c
{
Step s(m,0x4b298c,2);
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
// guest 0x4b298e
{
Step s(m,0x4b298e,2);
s.retire();
goto L4b29a6;
}
L4b2990:
// guest 0x4b2990
{
Step s(m,0x4b2990,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2993
{
Step s(m,0x4b2993,2);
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
// guest 0x4b2995
{
Step s(m,0x4b2995,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b299a
{
Step s(m,0x4b299a,2);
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
// guest 0x4b299c
{
Step s(m,0x4b299c,3);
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
// guest 0x4b299f
{
Step s(m,0x4b299f,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x4b29a1
{
Step s(m,0x4b29a1,3);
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
// guest 0x4b29a4
{
Step s(m,0x4b29a4,2);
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
L4b29a6:
// guest 0x4b29a6
{
Step s(m,0x4b29a6,2);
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
// guest 0x4b29a8
{
Step s(m,0x4b29a8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b29f3;
}
// guest 0x4b29aa
{
Step s(m,0x4b29aa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b29ad
{
Step s(m,0x4b29ad,2);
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
// guest 0x4b29af
{
Step s(m,0x4b29af,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b29b4
{
Step s(m,0x4b29b4,2);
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
// guest 0x4b29b6
{
Step s(m,0x4b29b6,3);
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
// guest 0x4b29b9
{
Step s(m,0x4b29b9,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4b29bb
{
Step s(m,0x4b29bb,3);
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
// guest 0x4b29be
{
Step s(m,0x4b29be,2);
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
// guest 0x4b29c0
{
Step s(m,0x4b29c0,2);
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
// guest 0x4b29c2
{
Step s(m,0x4b29c2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b29f3;
}
// guest 0x4b29c4
{
Step s(m,0x4b29c4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b29c8
{
Step s(m,0x4b29c8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b29cc
{
Step s(m,0x4b29cc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b29cf
{
Step s(m,0x4b29cf,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b29d4
{
Step s(m,0x4b29d4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b29d8
{
Step s(m,0x4b29d8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29d9
{
Step s(m,0x4b29d9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29da
{
Step s(m,0x4b29da,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29db
{
Step s(m,0x4b29db,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29dc
{
Step s(m,0x4b29dc,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29de
{
Step s(m,0x4b29de,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29df
{
Step s(m,0x4b29df,5);
return s.call(0x4b2980,0x4e8980,0x4b29e4);
}
L4b29e4:
// guest 0x4b29e4
{
Step s(m,0x4b29e4,3);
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
// guest 0x4b29e7
{
Step s(m,0x4b29e7,3);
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
// guest 0x4b29ea
{
Step s(m,0x4b29ea,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b29ed
{
Step s(m,0x4b29ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b29ee
{
Step s(m,0x4b29ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b29ef
{
Step s(m,0x4b29ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b29f0
{
Step s(m,0x4b29f0,3);
return s.ret(4);
}
L4b29f3:
// guest 0x4b29f3
{
Step s(m,0x4b29f3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b29f7
{
Step s(m,0x4b29f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b29fa
{
Step s(m,0x4b29fa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29fb
{
Step s(m,0x4b29fb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b29fc
{
Step s(m,0x4b29fc,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b2a00
{
Step s(m,0x4b2a00,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a01
{
Step s(m,0x4b2a01,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b2a03
{
Step s(m,0x4b2a03,5);
return s.call(0x4b2980,0x4b28a0,0x4b2a08);
}
L4b2a08:
// guest 0x4b2a08
{
Step s(m,0x4b2a08,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2a09
{
Step s(m,0x4b2a09,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b2a0a
{
Step s(m,0x4b2a0a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a0b
{
Step s(m,0x4b2a0b,3);
return s.ret(4);
}
}
Transfer fn_4b2a10(Machine& m,u32 pc){
switch(pc){
case 0x4b2a10:goto L4b2a10;
case 0x4b2a74:goto L4b2a74;
case 0x4b2a98:goto L4b2a98;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b2a10:
// guest 0x4b2a10
{
Step s(m,0x4b2a10,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a11
{
Step s(m,0x4b2a11,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a12
{
Step s(m,0x4b2a12,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b2a14
{
Step s(m,0x4b2a14,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a15
{
Step s(m,0x4b2a15,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2a18
{
Step s(m,0x4b2a18,2);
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
// guest 0x4b2a1a
{
Step s(m,0x4b2a1a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b2a20;
}
// guest 0x4b2a1c
{
Step s(m,0x4b2a1c,2);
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
// guest 0x4b2a1e
{
Step s(m,0x4b2a1e,2);
s.retire();
goto L4b2a36;
}
L4b2a20:
// guest 0x4b2a20
{
Step s(m,0x4b2a20,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a23
{
Step s(m,0x4b2a23,2);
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
// guest 0x4b2a25
{
Step s(m,0x4b2a25,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b2a2a
{
Step s(m,0x4b2a2a,2);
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
// guest 0x4b2a2c
{
Step s(m,0x4b2a2c,3);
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
// guest 0x4b2a2f
{
Step s(m,0x4b2a2f,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x4b2a31
{
Step s(m,0x4b2a31,3);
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
// guest 0x4b2a34
{
Step s(m,0x4b2a34,2);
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
L4b2a36:
// guest 0x4b2a36
{
Step s(m,0x4b2a36,2);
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
// guest 0x4b2a38
{
Step s(m,0x4b2a38,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b2a83;
}
// guest 0x4b2a3a
{
Step s(m,0x4b2a3a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b2a3d
{
Step s(m,0x4b2a3d,2);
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
// guest 0x4b2a3f
{
Step s(m,0x4b2a3f,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x4b2a44
{
Step s(m,0x4b2a44,2);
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
// guest 0x4b2a46
{
Step s(m,0x4b2a46,3);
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
// guest 0x4b2a49
{
Step s(m,0x4b2a49,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4b2a4b
{
Step s(m,0x4b2a4b,3);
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
// guest 0x4b2a4e
{
Step s(m,0x4b2a4e,2);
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
// guest 0x4b2a50
{
Step s(m,0x4b2a50,2);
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
// guest 0x4b2a52
{
Step s(m,0x4b2a52,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b2a83;
}
// guest 0x4b2a54
{
Step s(m,0x4b2a54,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a58
{
Step s(m,0x4b2a58,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b2a5c
{
Step s(m,0x4b2a5c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2a5f
{
Step s(m,0x4b2a5f,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4b2a64
{
Step s(m,0x4b2a64,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b2a68
{
Step s(m,0x4b2a68,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a69
{
Step s(m,0x4b2a69,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a6a
{
Step s(m,0x4b2a6a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a6b
{
Step s(m,0x4b2a6b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a6c
{
Step s(m,0x4b2a6c,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a6e
{
Step s(m,0x4b2a6e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a6f
{
Step s(m,0x4b2a6f,5);
return s.call(0x4b2a10,0x4ea270,0x4b2a74);
}
L4b2a74:
// guest 0x4b2a74
{
Step s(m,0x4b2a74,3);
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
// guest 0x4b2a77
{
Step s(m,0x4b2a77,3);
s.set_flag(512,carry(s.reg(28,4),0x28u,32));
s.set_flag(516,((s.reg(28,4)^0x28u^(s.reg(28,4)+0x28u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x28u,32));
s.put(28,4,add(s.reg(28,4),0x28u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b2a7a
{
Step s(m,0x4b2a7a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b2a7d
{
Step s(m,0x4b2a7d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2a7e
{
Step s(m,0x4b2a7e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b2a7f
{
Step s(m,0x4b2a7f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a80
{
Step s(m,0x4b2a80,3);
return s.ret(4);
}
L4b2a83:
// guest 0x4b2a83
{
Step s(m,0x4b2a83,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a87
{
Step s(m,0x4b2a87,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b2a8a
{
Step s(m,0x4b2a8a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a8b
{
Step s(m,0x4b2a8b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a8c
{
Step s(m,0x4b2a8c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b2a90
{
Step s(m,0x4b2a90,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b2a91
{
Step s(m,0x4b2a91,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b2a93
{
Step s(m,0x4b2a93,5);
return s.call(0x4b2a10,0x4b2910,0x4b2a98);
}
L4b2a98:
// guest 0x4b2a98
{
Step s(m,0x4b2a98,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b2a99
{
Step s(m,0x4b2a99,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b2a9a
{
Step s(m,0x4b2a9a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b2a9b
{
Step s(m,0x4b2a9b,3);
return s.ret(4);
}
}
Transfer fn_4b3770(Machine& m,u32 pc){
switch(pc){
case 0x4b3770:goto L4b3770;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b3770:
// guest 0x4b3770
{
Step s(m,0x4b3770,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b3774
{
Step s(m,0x4b3774,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b3778
{
Step s(m,0x4b3778,2);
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
// guest 0x4b377a
{
Step s(m,0x4b377a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b378d;
}
// guest 0x4b377c
{
Step s(m,0x4b377c,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b3780
{
Step s(m,0x4b3780,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L4b3781:
// guest 0x4b3781
{
Step s(m,0x4b3781,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x4b3783
{
Step s(m,0x4b3783,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b3785
{
Step s(m,0x4b3785,3);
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
// guest 0x4b3788
{
Step s(m,0x4b3788,2);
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
// guest 0x4b378a
{
Step s(m,0x4b378a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b3781;
}
// guest 0x4b378c
{
Step s(m,0x4b378c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L4b378d:
// guest 0x4b378d
{
Step s(m,0x4b378d,1);
return s.ret(0);
}
}
Transfer fn_4b4010(Machine& m,u32 pc){
switch(pc){
case 0x4b4010:goto L4b4010;
case 0x4b405e:goto L4b405e;
case 0x4b40be:goto L4b40be;
case 0x4b40d4:goto L4b40d4;
case 0x4b40e2:goto L4b40e2;
case 0x4b40f3:goto L4b40f3;
case 0x4b4112:goto L4b4112;
case 0x4b4156:goto L4b4156;
case 0x4b4170:goto L4b4170;
case 0x4b4188:goto L4b4188;
case 0x4b419e:goto L4b419e;
case 0x4b41a9:goto L4b41a9;
case 0x4b41bb:goto L4b41bb;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b4010:
// guest 0x4b4010
{
Step s(m,0x4b4010,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4014
{
Step s(m,0x4b4014,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4015
{
Step s(m,0x4b4015,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4016
{
Step s(m,0x4b4016,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b4018
{
Step s(m,0x4b4018,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b401a
{
Step s(m,0x4b401a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b401e
{
Step s(m,0x4b401e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b4021
{
Step s(m,0x4b4021,2);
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
// guest 0x4b4023
{
Step s(m,0x4b4023,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4024
{
Step s(m,0x4b4024,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b402a;
}
// guest 0x4b4026
{
Step s(m,0x4b4026,2);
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
// guest 0x4b4028
{
Step s(m,0x4b4028,2);
s.retire();
goto L4b4032;
}
L4b402a:
// guest 0x4b402a
{
Step s(m,0x4b402a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b402d
{
Step s(m,0x4b402d,2);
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
// guest 0x4b402f
{
Step s(m,0x4b402f,3);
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
L4b4032:
// guest 0x4b4032
{
Step s(m,0x4b4032,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b4036
{
Step s(m,0x4b4036,2);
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
// guest 0x4b4038
{
Step s(m,0x4b4038,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b41bf;
}
// guest 0x4b403e
{
Step s(m,0x4b403e,2);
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
// guest 0x4b4040
{
Step s(m,0x4b4040,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b4046;
}
// guest 0x4b4042
{
Step s(m,0x4b4042,2);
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
// guest 0x4b4044
{
Step s(m,0x4b4044,2);
s.retire();
goto L4b404e;
}
L4b4046:
// guest 0x4b4046
{
Step s(m,0x4b4046,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4049
{
Step s(m,0x4b4049,2);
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
// guest 0x4b404b
{
Step s(m,0x4b404b,3);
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
L4b404e:
// guest 0x4b404e
{
Step s(m,0x4b404e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x4b4053
{
Step s(m,0x4b4053,2);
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
// guest 0x4b4055
{
Step s(m,0x4b4055,2);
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
// guest 0x4b4057
{
Step s(m,0x4b4057,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b405e;
}
// guest 0x4b4059
{
Step s(m,0x4b4059,5);
return s.call(0x4b4010,0x4b3710,0x4b405e);
}
L4b405e:
// guest 0x4b405e
{
Step s(m,0x4b405e,2);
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
// guest 0x4b4060
{
Step s(m,0x4b4060,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b4066;
}
// guest 0x4b4062
{
Step s(m,0x4b4062,2);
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
// guest 0x4b4064
{
Step s(m,0x4b4064,2);
s.retire();
goto L4b406e;
}
L4b4066:
// guest 0x4b4066
{
Step s(m,0x4b4066,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4069
{
Step s(m,0x4b4069,2);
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
// guest 0x4b406b
{
Step s(m,0x4b406b,3);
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
L4b406e:
// guest 0x4b406e
{
Step s(m,0x4b406e,2);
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
// guest 0x4b4070
{
Step s(m,0x4b4070,2);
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
// guest 0x4b4072
{
Step s(m,0x4b4072,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4073
{
Step s(m,0x4b4073,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b412d;
}
// guest 0x4b4079
{
Step s(m,0x4b4079,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x4b407b
{
Step s(m,0x4b407b,2);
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
// guest 0x4b407d
{
Step s(m,0x4b407d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x4b4082
{
Step s(m,0x4b4082,2);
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
// guest 0x4b4084
{
Step s(m,0x4b4084,2);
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
// guest 0x4b4086
{
Step s(m,0x4b4086,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b408c;
}
// guest 0x4b4088
{
Step s(m,0x4b4088,2);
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
// guest 0x4b408a
{
Step s(m,0x4b408a,2);
s.retire();
goto L4b408e;
}
L4b408c:
// guest 0x4b408c
{
Step s(m,0x4b408c,2);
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
L4b408e:
// guest 0x4b408e
{
Step s(m,0x4b408e,2);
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
// guest 0x4b4090
{
Step s(m,0x4b4090,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b4096;
}
// guest 0x4b4092
{
Step s(m,0x4b4092,2);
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
// guest 0x4b4094
{
Step s(m,0x4b4094,2);
s.retire();
goto L4b409e;
}
L4b4096:
// guest 0x4b4096
{
Step s(m,0x4b4096,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4099
{
Step s(m,0x4b4099,2);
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
// guest 0x4b409b
{
Step s(m,0x4b409b,3);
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
L4b409e:
// guest 0x4b409e
{
Step s(m,0x4b409e,2);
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
// guest 0x4b40a0
{
Step s(m,0x4b40a0,2);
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
// guest 0x4b40a2
{
Step s(m,0x4b40a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b40b6;
}
// guest 0x4b40a4
{
Step s(m,0x4b40a4,2);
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
// guest 0x4b40a6
{
Step s(m,0x4b40a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b40ac;
}
// guest 0x4b40a8
{
Step s(m,0x4b40a8,2);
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
// guest 0x4b40aa
{
Step s(m,0x4b40aa,2);
s.retire();
goto L4b40b4;
}
L4b40ac:
// guest 0x4b40ac
{
Step s(m,0x4b40ac,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b40af
{
Step s(m,0x4b40af,2);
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
// guest 0x4b40b1
{
Step s(m,0x4b40b1,3);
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
L4b40b4:
// guest 0x4b40b4
{
Step s(m,0x4b40b4,2);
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
L4b40b6:
// guest 0x4b40b6
{
Step s(m,0x4b40b6,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40b8
{
Step s(m,0x4b40b8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40b9
{
Step s(m,0x4b40b9,5);
return s.call(0x4b4010,0x7b2480,0x4b40be);
}
L4b40be:
// guest 0x4b40be
{
Step s(m,0x4b40be,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b40c1
{
Step s(m,0x4b40c1,3);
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
// guest 0x4b40c4
{
Step s(m,0x4b40c4,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x4b40c6
{
Step s(m,0x4b40c6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b40ca
{
Step s(m,0x4b40ca,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40cb
{
Step s(m,0x4b40cb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40cc
{
Step s(m,0x4b40cc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40cd
{
Step s(m,0x4b40cd,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b40cf
{
Step s(m,0x4b40cf,5);
return s.call(0x4b4010,0x7b2800,0x4b40d4);
}
L4b40d4:
// guest 0x4b40d4
{
Step s(m,0x4b40d4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b40d8
{
Step s(m,0x4b40d8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40d9
{
Step s(m,0x4b40d9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40da
{
Step s(m,0x4b40da,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40db
{
Step s(m,0x4b40db,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b40dd
{
Step s(m,0x4b40dd,5);
return s.call(0x4b4010,0x669e20,0x4b40e2);
}
L4b40e2:
// guest 0x4b40e2
{
Step s(m,0x4b40e2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b40e6
{
Step s(m,0x4b40e6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40e7
{
Step s(m,0x4b40e7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b40ea
{
Step s(m,0x4b40ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40eb
{
Step s(m,0x4b40eb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b40ec
{
Step s(m,0x4b40ec,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b40ee
{
Step s(m,0x4b40ee,5);
return s.call(0x4b4010,0x7b2800,0x4b40f3);
}
L4b40f3:
// guest 0x4b40f3
{
Step s(m,0x4b40f3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b40f6
{
Step s(m,0x4b40f6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b40f8
{
Step s(m,0x4b40f8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b40fe;
}
// guest 0x4b40fa
{
Step s(m,0x4b40fa,2);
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
// guest 0x4b40fc
{
Step s(m,0x4b40fc,2);
s.retire();
goto L4b4106;
}
L4b40fe:
// guest 0x4b40fe
{
Step s(m,0x4b40fe,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b4101
{
Step s(m,0x4b4101,2);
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
// guest 0x4b4103
{
Step s(m,0x4b4103,3);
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
L4b4106:
// guest 0x4b4106
{
Step s(m,0x4b4106,2);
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
// guest 0x4b4108
{
Step s(m,0x4b4108,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b410a
{
Step s(m,0x4b410a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b4115;
}
// guest 0x4b410c
{
Step s(m,0x4b410c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b410d
{
Step s(m,0x4b410d,5);
return s.call(0x4b4010,0x694fc6,0x4b4112);
}
L4b4112:
// guest 0x4b4112
{
Step s(m,0x4b4112,3);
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
L4b4115:
// guest 0x4b4115
{
Step s(m,0x4b4115,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b4119
{
Step s(m,0x4b4119,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b411d
{
Step s(m,0x4b411d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b4120
{
Step s(m,0x4b4120,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b4121
{
Step s(m,0x4b4121,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b4122
{
Step s(m,0x4b4122,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b4125
{
Step s(m,0x4b4125,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b4128
{
Step s(m,0x4b4128,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b4129
{
Step s(m,0x4b4129,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b412a
{
Step s(m,0x4b412a,3);
return s.ret(12);
}
L4b412d:
// guest 0x4b412d
{
Step s(m,0x4b412d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4b4130
{
Step s(m,0x4b4130,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b4134
{
Step s(m,0x4b4134,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x4b4136
{
Step s(m,0x4b4136,2);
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
// guest 0x4b4138
{
Step s(m,0x4b4138,3);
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
// guest 0x4b413b
{
Step s(m,0x4b413b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4142
{
Step s(m,0x4b4142,2);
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
// guest 0x4b4144
{
Step s(m,0x4b4144,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b4148
{
Step s(m,0x4b4148,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b414a
{
Step s(m,0x4b414a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b4192;
}
// guest 0x4b414c
{
Step s(m,0x4b414c,2);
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
// guest 0x4b414e
{
Step s(m,0x4b414e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b414f
{
Step s(m,0x4b414f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4150
{
Step s(m,0x4b4150,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4151
{
Step s(m,0x4b4151,5);
return s.call(0x4b4010,0x7b2800,0x4b4156);
}
L4b4156:
// guest 0x4b4156
{
Step s(m,0x4b4156,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4159
{
Step s(m,0x4b4159,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x4b415b
{
Step s(m,0x4b415b,2);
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
// guest 0x4b415d
{
Step s(m,0x4b415d,3);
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
// guest 0x4b4160
{
Step s(m,0x4b4160,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b4164
{
Step s(m,0x4b4164,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4165
{
Step s(m,0x4b4165,2);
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
// guest 0x4b4167
{
Step s(m,0x4b4167,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4168
{
Step s(m,0x4b4168,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4169
{
Step s(m,0x4b4169,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b416b
{
Step s(m,0x4b416b,5);
return s.call(0x4b4010,0x669e20,0x4b4170);
}
L4b4170:
// guest 0x4b4170
{
Step s(m,0x4b4170,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4174
{
Step s(m,0x4b4174,3);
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
// guest 0x4b4177
{
Step s(m,0x4b4177,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b417a
{
Step s(m,0x4b417a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b417e
{
Step s(m,0x4b417e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b417f
{
Step s(m,0x4b417f,2);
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
// guest 0x4b4181
{
Step s(m,0x4b4181,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4182
{
Step s(m,0x4b4182,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4183
{
Step s(m,0x4b4183,5);
return s.call(0x4b4010,0x4b3770,0x4b4188);
}
L4b4188:
// guest 0x4b4188
{
Step s(m,0x4b4188,3);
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
// guest 0x4b418b
{
Step s(m,0x4b418b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4b418c
{
Step s(m,0x4b418c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b418d
{
Step s(m,0x4b418d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b418e
{
Step s(m,0x4b418e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b418f
{
Step s(m,0x4b418f,3);
return s.ret(12);
}
L4b4192:
// guest 0x4b4192
{
Step s(m,0x4b4192,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4193
{
Step s(m,0x4b4193,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x4b4195
{
Step s(m,0x4b4195,2);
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
// guest 0x4b4197
{
Step s(m,0x4b4197,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4198
{
Step s(m,0x4b4198,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4199
{
Step s(m,0x4b4199,5);
return s.call(0x4b4010,0x7b2800,0x4b419e);
}
L4b419e:
// guest 0x4b419e
{
Step s(m,0x4b419e,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b419f
{
Step s(m,0x4b419f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41a0
{
Step s(m,0x4b41a0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41a1
{
Step s(m,0x4b41a1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b41a4
{
Step s(m,0x4b41a4,5);
return s.call(0x4b4010,0x50aaa0,0x4b41a9);
}
L4b41a9:
// guest 0x4b41a9
{
Step s(m,0x4b41a9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b41ad
{
Step s(m,0x4b41ad,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b41b1
{
Step s(m,0x4b41b1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41b2
{
Step s(m,0x4b41b2,2);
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
// guest 0x4b41b4
{
Step s(m,0x4b41b4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41b5
{
Step s(m,0x4b41b5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41b6
{
Step s(m,0x4b41b6,5);
return s.call(0x4b4010,0x4b3770,0x4b41bb);
}
L4b41bb:
// guest 0x4b41bb
{
Step s(m,0x4b41bb,3);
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
// guest 0x4b41be
{
Step s(m,0x4b41be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L4b41bf:
// guest 0x4b41bf
{
Step s(m,0x4b41bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b41c0
{
Step s(m,0x4b41c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b41c1
{
Step s(m,0x4b41c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b41c2
{
Step s(m,0x4b41c2,3);
return s.ret(12);
}
}
Transfer fn_4b41d0(Machine& m,u32 pc){
switch(pc){
case 0x4b41d0:goto L4b41d0;
case 0x4b421a:goto L4b421a;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b41d0:
// guest 0x4b41d0
{
Step s(m,0x4b41d0,3);
s.set_flag(512,carry(s.reg(4,4),0x24u,32));
s.set_flag(516,((s.reg(4,4)^0x24u^(s.reg(4,4)+0x24u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x24u,32));
s.put(4,4,add(s.reg(4,4),0x24u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b41d3
{
Step s(m,0x4b41d3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b41d4
{
Step s(m,0x4b41d4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b41d7
{
Step s(m,0x4b41d7,2);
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
// guest 0x4b41d9
{
Step s(m,0x4b41d9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b41df;
}
// guest 0x4b41db
{
Step s(m,0x4b41db,2);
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
// guest 0x4b41dd
{
Step s(m,0x4b41dd,2);
s.retire();
goto L4b41e7;
}
L4b41df:
// guest 0x4b41df
{
Step s(m,0x4b41df,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b41e2
{
Step s(m,0x4b41e2,2);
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
// guest 0x4b41e4
{
Step s(m,0x4b41e4,3);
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
L4b41e7:
// guest 0x4b41e7
{
Step s(m,0x4b41e7,2);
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
// guest 0x4b41e9
{
Step s(m,0x4b41e9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b420a;
}
// guest 0x4b41eb
{
Step s(m,0x4b41eb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b41ee
{
Step s(m,0x4b41ee,2);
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
// guest 0x4b41f0
{
Step s(m,0x4b41f0,3);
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
// guest 0x4b41f3
{
Step s(m,0x4b41f3,2);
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
// guest 0x4b41f5
{
Step s(m,0x4b41f5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b420a;
}
// guest 0x4b41f7
{
Step s(m,0x4b41f7,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b41fa
{
Step s(m,0x4b41fa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b41fe
{
Step s(m,0x4b41fe,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b4200
{
Step s(m,0x4b4200,3);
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
// guest 0x4b4203
{
Step s(m,0x4b4203,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b4206
{
Step s(m,0x4b4206,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b4207
{
Step s(m,0x4b4207,3);
return s.ret(4);
}
L4b420a:
// guest 0x4b420a
{
Step s(m,0x4b420a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b420d
{
Step s(m,0x4b420d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b4211
{
Step s(m,0x4b4211,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4212
{
Step s(m,0x4b4212,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4214
{
Step s(m,0x4b4214,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4215
{
Step s(m,0x4b4215,5);
return s.call(0x4b41d0,0x4b4010,0x4b421a);
}
L4b421a:
// guest 0x4b421a
{
Step s(m,0x4b421a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b421b
{
Step s(m,0x4b421b,3);
return s.ret(4);
}
}
Transfer fn_4b42a0(Machine& m,u32 pc){
switch(pc){
case 0x4b42a0:goto L4b42a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b42a0:
// guest 0x4b42a0
{
Step s(m,0x4b42a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b42a1
{
Step s(m,0x4b42a1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b42a2
{
Step s(m,0x4b42a2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b42a3
{
Step s(m,0x4b42a3,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b42a6
{
Step s(m,0x4b42a6,2);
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
// guest 0x4b42a8
{
Step s(m,0x4b42a8,2);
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
L4b42aa:
// guest 0x4b42aa
{
Step s(m,0x4b42aa,2);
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
// guest 0x4b42ac
{
Step s(m,0x4b42ac,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b42b0
{
Step s(m,0x4b42b0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b42d3;
}
// guest 0x4b42b2
{
Step s(m,0x4b42b2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b42b5
{
Step s(m,0x4b42b5,2);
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
// guest 0x4b42b7
{
Step s(m,0x4b42b7,3);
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
// guest 0x4b42ba
{
Step s(m,0x4b42ba,2);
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
// guest 0x4b42bc
{
Step s(m,0x4b42bc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b42d3;
}
// guest 0x4b42be
{
Step s(m,0x4b42be,2);
s.put(8,4,s.reg(28,4));
s.retire();
}
// guest 0x4b42c0
{
Step s(m,0x4b42c0,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(0,4),t3,32));
s.set_flag(516,((s.reg(0,4)^t3^(s.reg(0,4)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t3,32));
[[maybe_unused]] const Word t6=sub(s.reg(0,4),t3,32);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x4b42c3
{
Step s(m,0x4b42c3,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b42c6
{
Step s(m,0x4b42c6,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L4b42cc;
}
// guest 0x4b42c8
{
Step s(m,0x4b42c8,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
L4b42cc:
// guest 0x4b42cc
{
Step s(m,0x4b42cc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b42ce
{
Step s(m,0x4b42ce,3);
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
// guest 0x4b42d1
{
Step s(m,0x4b42d1,2);
s.retire();
goto L4b42aa;
}
L4b42d3:
// guest 0x4b42d3
{
Step s(m,0x4b42d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b42d4
{
Step s(m,0x4b42d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b42d5
{
Step s(m,0x4b42d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b42d6
{
Step s(m,0x4b42d6,1);
return s.ret(0);
}
}
Transfer fn_4b42e0(Machine& m,u32 pc){
switch(pc){
case 0x4b42e0:goto L4b42e0;
case 0x4b42f4:goto L4b42f4;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b42e0:
// guest 0x4b42e0
{
Step s(m,0x4b42e0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b42e1
{
Step s(m,0x4b42e1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b42e3
{
Step s(m,0x4b42e3,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x64u,32);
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
// guest 0x4b42e7
{
Step s(m,0x4b42e7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b4301;
}
// guest 0x4b42e9
{
Step s(m,0x4b42e9,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xacu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b42ef
{
Step s(m,0x4b42ef,5);
return s.call(0x4b42e0,0x4dc150,0x4b42f4);
}
L4b42f4:
// guest 0x4b42f4
{
Step s(m,0x4b42f4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b42f6
{
Step s(m,0x4b42f6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b4301;
}
// guest 0x4b42f8
{
Step s(m,0x4b42f8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x65u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(0,1),8));
s.set_flag(516,((t2^s.reg(0,1)^(t2-s.reg(0,1)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(0,1),8));
[[maybe_unused]] const Word t5=sub(t2,s.reg(0,1),8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4b42fb
{
Step s(m,0x4b42fb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b4301;
}
// guest 0x4b42fd
{
Step s(m,0x4b42fd,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4b42ff
{
Step s(m,0x4b42ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b4300
{
Step s(m,0x4b4300,1);
return s.ret(0);
}
L4b4301:
// guest 0x4b4301
{
Step s(m,0x4b4301,2);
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
// guest 0x4b4303
{
Step s(m,0x4b4303,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b4304
{
Step s(m,0x4b4304,1);
return s.ret(0);
}
}
Transfer fn_4b4c20(Machine& m,u32 pc){
switch(pc){
case 0x4b4c20:goto L4b4c20;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b4c20:
// guest 0x4b4c20
{
Step s(m,0x4b4c20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4c21
{
Step s(m,0x4b4c21,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4c24
{
Step s(m,0x4b4c24,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b4c28
{
Step s(m,0x4b4c28,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(4,4,t2);
s.retire();
}
// guest 0x4b4c2b
{
Step s(m,0x4b4c2b,2);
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
// guest 0x4b4c2d
{
Step s(m,0x4b4c2d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b4c31
{
Step s(m,0x4b4c31,7);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b4c38
{
Step s(m,0x4b4c38,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b4c3a
{
Step s(m,0x4b4c3a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b4c40;
}
// guest 0x4b4c3c
{
Step s(m,0x4b4c3c,4);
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
L4b4c40:
// guest 0x4b4c40
{
Step s(m,0x4b4c40,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b4c41
{
Step s(m,0x4b4c41,3);
return s.ret(8);
}
}
Transfer fn_4b5270(Machine& m,u32 pc){
switch(pc){
case 0x4b5270:goto L4b5270;
case 0x4b5291:goto L4b5291;
case 0x4b5314:goto L4b5314;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b5270:
// guest 0x4b5270
{
Step s(m,0x4b5270,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b5271
{
Step s(m,0x4b5271,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b5275
{
Step s(m,0x4b5275,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b5276
{
Step s(m,0x4b5276,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b527a
{
Step s(m,0x4b527a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b527b
{
Step s(m,0x4b527b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4b527d
{
Step s(m,0x4b527d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b5280
{
Step s(m,0x4b5280,2);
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
// guest 0x4b5282
{
Step s(m,0x4b5282,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b52ba;
}
// guest 0x4b5284
{
Step s(m,0x4b5284,2);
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
// guest 0x4b5286
{
Step s(m,0x4b5286,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b52ba;
}
// guest 0x4b5288
{
Step s(m,0x4b5288,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b528b
{
Step s(m,0x4b528b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b528c
{
Step s(m,0x4b528c,5);
return s.call(0x4b5270,0x629600,0x4b5291);
}
L4b5291:
// guest 0x4b5291
{
Step s(m,0x4b5291,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b5294
{
Step s(m,0x4b5294,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b5297
{
Step s(m,0x4b5297,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b529a
{
Step s(m,0x4b529a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b52a1
{
Step s(m,0x4b52a1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b52a3
{
Step s(m,0x4b52a3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b52a6
{
Step s(m,0x4b52a6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b52a9
{
Step s(m,0x4b52a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b52ac
{
Step s(m,0x4b52ac,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4b52ae
{
Step s(m,0x4b52ae,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b52b2
{
Step s(m,0x4b52b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b52b3
{
Step s(m,0x4b52b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b52b4
{
Step s(m,0x4b52b4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b52b6
{
Step s(m,0x4b52b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b52b7
{
Step s(m,0x4b52b7,3);
return s.ret(12);
}
L4b52ba:
// guest 0x4b52ba
{
Step s(m,0x4b52ba,2);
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
// guest 0x4b52bc
{
Step s(m,0x4b52bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b5318;
}
// guest 0x4b52be
{
Step s(m,0x4b52be,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4b52c0:
// guest 0x4b52c0
{
Step s(m,0x4b52c0,4);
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
// guest 0x4b52c4
{
Step s(m,0x4b52c4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b52c6
{
Step s(m,0x4b52c6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b5307;
}
// guest 0x4b52c8
{
Step s(m,0x4b52c8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b52cb
{
Step s(m,0x4b52cb,4);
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
// guest 0x4b52cf
{
Step s(m,0x4b52cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b52ec;
}
// guest 0x4b52d1
{
Step s(m,0x4b52d1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b52d3
{
Step s(m,0x4b52d3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b52d5
{
Step s(m,0x4b52d5,4);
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
// guest 0x4b52d9
{
Step s(m,0x4b52d9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b5307;
}
// guest 0x4b52db
{
Step s(m,0x4b52db,2);
s.retire();
goto L4b52e0;
}
L4b52e0:
// guest 0x4b52e0
{
Step s(m,0x4b52e0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b52e2
{
Step s(m,0x4b52e2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b52e4
{
Step s(m,0x4b52e4,4);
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
// guest 0x4b52e8
{
Step s(m,0x4b52e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b52e0;
}
// guest 0x4b52ea
{
Step s(m,0x4b52ea,2);
s.retire();
goto L4b5307;
}
L4b52ec:
// guest 0x4b52ec
{
Step s(m,0x4b52ec,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b52ef
{
Step s(m,0x4b52ef,4);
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
// guest 0x4b52f3
{
Step s(m,0x4b52f3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b5305;
}
L4b52f5:
// guest 0x4b52f5
{
Step s(m,0x4b52f5,3);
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
// guest 0x4b52f8
{
Step s(m,0x4b52f8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b5305;
}
// guest 0x4b52fa
{
Step s(m,0x4b52fa,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4b52fc
{
Step s(m,0x4b52fc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b52ff
{
Step s(m,0x4b52ff,4);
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
// guest 0x4b5303
{
Step s(m,0x4b5303,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b52f5;
}
L4b5305:
// guest 0x4b5305
{
Step s(m,0x4b5305,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L4b5307:
// guest 0x4b5307
{
Step s(m,0x4b5307,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b5308
{
Step s(m,0x4b5308,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b530c
{
Step s(m,0x4b530c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b530d
{
Step s(m,0x4b530d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b530f
{
Step s(m,0x4b530f,5);
return s.call(0x4b5270,0x4b4970,0x4b5314);
}
L4b5314:
// guest 0x4b5314
{
Step s(m,0x4b5314,2);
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
// guest 0x4b5316
{
Step s(m,0x4b5316,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b52c0;
}
L4b5318:
// guest 0x4b5318
{
Step s(m,0x4b5318,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b531c
{
Step s(m,0x4b531c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b531d
{
Step s(m,0x4b531d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4b531f
{
Step s(m,0x4b531f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b5320
{
Step s(m,0x4b5320,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b5321
{
Step s(m,0x4b5321,3);
return s.ret(12);
}
}
Transfer fn_4b59e0(Machine& m,u32 pc){
switch(pc){
case 0x4b59e0:goto L4b59e0;
case 0x4b59f7:goto L4b59f7;
case 0x4b5a00:goto L4b5a00;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b59e0:
// guest 0x4b59e0
{
Step s(m,0x4b59e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59e1
{
Step s(m,0x4b59e1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59e2
{
Step s(m,0x4b59e2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b59e4
{
Step s(m,0x4b59e4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b59e7
{
Step s(m,0x4b59e7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4b59e9
{
Step s(m,0x4b59e9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59ea
{
Step s(m,0x4b59ea,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59eb
{
Step s(m,0x4b59eb,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4b59ef
{
Step s(m,0x4b59ef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59f0
{
Step s(m,0x4b59f0,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4b59f2
{
Step s(m,0x4b59f2,5);
return s.call(0x4b59e0,0x4b5270,0x4b59f7);
}
L4b59f7:
// guest 0x4b59f7
{
Step s(m,0x4b59f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b59fa
{
Step s(m,0x4b59fa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b59fb
{
Step s(m,0x4b59fb,5);
return s.call(0x4b59e0,0x694fc6,0x4b5a00);
}
L4b5a00:
// guest 0x4b5a00
{
Step s(m,0x4b5a00,3);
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
// guest 0x4b5a03
{
Step s(m,0x4b5a03,2);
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
// guest 0x4b5a05
{
Step s(m,0x4b5a05,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b5a08
{
Step s(m,0x4b5a08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b5a0b
{
Step s(m,0x4b5a0b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b5a0c
{
Step s(m,0x4b5a0c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4b5a0d
{
Step s(m,0x4b5a0d,1);
return s.ret(0);
}
}
Transfer fn_4b75b0(Machine& m,u32 pc){
switch(pc){
case 0x4b75b0:goto L4b75b0;
case 0x4b75c1:goto L4b75c1;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b75b0:
// guest 0x4b75b0
{
Step s(m,0x4b75b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b75b1
{
Step s(m,0x4b75b1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b75b3
{
Step s(m,0x4b75b3,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x4b75b7
{
Step s(m,0x4b75b7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b75ce;
}
// guest 0x4b75b9
{
Step s(m,0x4b75b9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b75bc
{
Step s(m,0x4b75bc,5);
return s.call(0x4b75b0,0x4dc150,0x4b75c1);
}
L4b75c1:
// guest 0x4b75c1
{
Step s(m,0x4b75c1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b75c3
{
Step s(m,0x4b75c3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b75ce;
}
// guest 0x4b75c5
{
Step s(m,0x4b75c5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(0,1),8));
s.set_flag(516,((t2^s.reg(0,1)^(t2-s.reg(0,1)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(0,1),8));
[[maybe_unused]] const Word t5=sub(t2,s.reg(0,1),8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4b75c8
{
Step s(m,0x4b75c8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b75ce;
}
// guest 0x4b75ca
{
Step s(m,0x4b75ca,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4b75cc
{
Step s(m,0x4b75cc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b75cd
{
Step s(m,0x4b75cd,1);
return s.ret(0);
}
L4b75ce:
// guest 0x4b75ce
{
Step s(m,0x4b75ce,2);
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
// guest 0x4b75d0
{
Step s(m,0x4b75d0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b75d1
{
Step s(m,0x4b75d1,1);
return s.ret(0);
}
}
Transfer fn_4b90e0(Machine& m,u32 pc){
switch(pc){
case 0x4b90e0:goto L4b90e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b90e0:
// guest 0x4b90e0
{
Step s(m,0x4b90e0,3);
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
// guest 0x4b90e3
{
Step s(m,0x4b90e3,1);
return s.ret(0);
}
}
Transfer fn_4b90f0(Machine& m,u32 pc){
switch(pc){
case 0x4b90f0:goto L4b90f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b90f0:
// guest 0x4b90f0
{
Step s(m,0x4b90f0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.set_flag(512,carry(t0,0xffffffffu,32));
s.set_flag(516,((t0^0xffffffffu^(t0+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(t0,0xffffffffu,32));
[[maybe_unused]] const Word t3=add(t0,0xffffffffu,32);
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
// guest 0x4b90f3
{
Step s(m,0x4b90f3,1);
return s.ret(0);
}
}
Transfer fn_4b9120(Machine& m,u32 pc){
switch(pc){
case 0x4b9120:goto L4b9120;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b9120:
// guest 0x4b9120
{
Step s(m,0x4b9120,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x4b9125
{
Step s(m,0x4b9125,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.load(0xa58a54u,1),s.reg(0,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b912b
{
Step s(m,0x4b912b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b913d;
}
// guest 0x4b912d
{
Step s(m,0x4b912d,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.store(0xa58a54u,4,bit_or(s.load(0xa58a54u,4),s.reg(0,4),32));
s.set_flag(519,sless(s.load(0xa58a54u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa58a54u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa58a54u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b9133
{
Step s(m,0x4b9133,10);
s.store(0xa57a50u,4,0x0u);
s.retire();
}
L4b913d:
// guest 0x4b913d
{
Step s(m,0x4b913d,5);
s.put(0,4,0xa57a50u);
s.retire();
}
// guest 0x4b9142
{
Step s(m,0x4b9142,1);
return s.ret(0);
}
}
Transfer fn_4b9400(Machine& m,u32 pc){
switch(pc){
case 0x4b9400:goto L4b9400;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b9400:
// guest 0x4b9400
{
Step s(m,0x4b9400,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b9403
{
Step s(m,0x4b9403,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4b9405
{
Step s(m,0x4b9405,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b9408;
}
// guest 0x4b9407
{
Step s(m,0x4b9407,1);
return s.ret(0);
}
L4b9408:
// guest 0x4b9408
{
Step s(m,0x4b9408,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b940b
{
Step s(m,0x4b940b,2);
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
// guest 0x4b940d
{
Step s(m,0x4b940d,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4b9412
{
Step s(m,0x4b9412,2);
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
// guest 0x4b9414
{
Step s(m,0x4b9414,3);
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
// guest 0x4b9417
{
Step s(m,0x4b9417,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4b9419
{
Step s(m,0x4b9419,3);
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
// guest 0x4b941c
{
Step s(m,0x4b941c,2);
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
// guest 0x4b941e
{
Step s(m,0x4b941e,1);
return s.ret(0);
}
}
Transfer fn_4b9540(Machine& m,u32 pc){
switch(pc){
case 0x4b9540:goto L4b9540;
case 0x4b955b:goto L4b955b;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b9540:
// guest 0x4b9540
{
Step s(m,0x4b9540,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9541
{
Step s(m,0x4b9541,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4b9545
{
Step s(m,0x4b9545,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9546
{
Step s(m,0x4b9546,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b954a
{
Step s(m,0x4b954a,2);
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
// guest 0x4b954c
{
Step s(m,0x4b954c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b954d
{
Step s(m,0x4b954d,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b9551
{
Step s(m,0x4b9551,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b9565;
}
L4b9553:
// guest 0x4b9553
{
Step s(m,0x4b9553,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9554
{
Step s(m,0x4b9554,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4b9556
{
Step s(m,0x4b9556,5);
return s.call(0x4b9540,0x4bb030,0x4b955b);
}
L4b955b:
// guest 0x4b955b
{
Step s(m,0x4b955b,3);
s.set_flag(512,carry(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x60u,32));
s.put(24,4,add(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b955e
{
Step s(m,0x4b955e,3);
s.set_flag(512,carry(s.reg(28,4),0x60u,32));
s.set_flag(516,((s.reg(28,4)^0x60u^(s.reg(28,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x60u,32));
s.put(28,4,add(s.reg(28,4),0x60u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b9561
{
Step s(m,0x4b9561,2);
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
// guest 0x4b9563
{
Step s(m,0x4b9563,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b9553;
}
L4b9565:
// guest 0x4b9565
{
Step s(m,0x4b9565,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x4b9567
{
Step s(m,0x4b9567,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b9568
{
Step s(m,0x4b9568,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b9569
{
Step s(m,0x4b9569,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4b956a
{
Step s(m,0x4b956a,1);
return s.ret(0);
}
}
Transfer fn_4b9570(Machine& m,u32 pc){
switch(pc){
case 0x4b9570:goto L4b9570;
case 0x4b959b:goto L4b959b;
case 0x4b95a2:goto L4b95a2;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b9570:
// guest 0x4b9570
{
Step s(m,0x4b9570,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9571
{
Step s(m,0x4b9571,2);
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
// guest 0x4b9573
{
Step s(m,0x4b9573,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9574
{
Step s(m,0x4b9574,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4b9578
{
Step s(m,0x4b9578,2);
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
// guest 0x4b957a
{
Step s(m,0x4b957a,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4b957c
{
Step s(m,0x4b957c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b957f
{
Step s(m,0x4b957f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b9582
{
Step s(m,0x4b9582,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b9585
{
Step s(m,0x4b9585,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b958e;
}
// guest 0x4b9587
{
Step s(m,0x4b9587,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b9588
{
Step s(m,0x4b9588,2);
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
// guest 0x4b958a
{
Step s(m,0x4b958a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b958b
{
Step s(m,0x4b958b,3);
return s.ret(4);
}
L4b958e:
// guest 0x4b958e
{
Step s(m,0x4b958e,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x2aaaaaau,32));
s.set_flag(516,((t0^0x2aaaaaau^(t0-0x2aaaaaau))>>4)&1);
s.set_flag(523,sborrow(t0,0x2aaaaaau,32));
[[maybe_unused]] const Word t3=sub(t0,0x2aaaaaau,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4b9594
{
Step s(m,0x4b9594,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b959b;
}
// guest 0x4b9596
{
Step s(m,0x4b9596,5);
return s.call(0x4b9570,0x4b94e0,0x4b959b);
}
L4b959b:
// guest 0x4b959b
{
Step s(m,0x4b959b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b959c
{
Step s(m,0x4b959c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b959d
{
Step s(m,0x4b959d,5);
return s.call(0x4b9570,0x4b9420,0x4b95a2);
}
L4b95a2:
// guest 0x4b95a2
{
Step s(m,0x4b95a2,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4b95a5
{
Step s(m,0x4b95a5,3);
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
// guest 0x4b95a8
{
Step s(m,0x4b95a8,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,shl(s.reg(4,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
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
// guest 0x4b95ab
{
Step s(m,0x4b95ab,2);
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
// guest 0x4b95ad
{
Step s(m,0x4b95ad,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b95b0
{
Step s(m,0x4b95b0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b95b3
{
Step s(m,0x4b95b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4b95b4
{
Step s(m,0x4b95b4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4b95b7
{
Step s(m,0x4b95b7,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4b95b9
{
Step s(m,0x4b95b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b95ba
{
Step s(m,0x4b95ba,3);
return s.ret(4);
}
}
Transfer fn_4b9ad0(Machine& m,u32 pc){
switch(pc){
case 0x4b9ad0:goto L4b9ad0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4b9ad0:
// guest 0x4b9ad0
{
Step s(m,0x4b9ad0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4b9ad3
{
Step s(m,0x4b9ad3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4b9ad4
{
Step s(m,0x4b9ad4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4b9ad7
{
Step s(m,0x4b9ad7,2);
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
// guest 0x4b9ad9
{
Step s(m,0x4b9ad9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b9af9;
}
// guest 0x4b9adb
{
Step s(m,0x4b9adb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4b9adf
{
Step s(m,0x4b9adf,1);
s.retire();
}
L4b9ae0:
// guest 0x4b9ae0
{
Step s(m,0x4b9ae0,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x4b9ae2
{
Step s(m,0x4b9ae2,3);
s.set_flag(512,carry(s.reg(0,4),0x60u,32));
s.set_flag(516,((s.reg(0,4)^0x60u^(s.reg(0,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x60u,32));
s.put(0,4,add(s.reg(0,4),0x60u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4b9ae5
{
Step s(m,0x4b9ae5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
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
// guest 0x4b9ae8
{
Step s(m,0x4b9ae8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4b9af2;
}
// guest 0x4b9aea
{
Step s(m,0x4b9aea,2);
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
// guest 0x4b9aec
{
Step s(m,0x4b9aec,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4b9ae0;
}
// guest 0x4b9aee
{
Step s(m,0x4b9aee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b9aef
{
Step s(m,0x4b9aef,3);
return s.ret(4);
}
L4b9af2:
// guest 0x4b9af2
{
Step s(m,0x4b9af2,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
L4b9af9:
// guest 0x4b9af9
{
Step s(m,0x4b9af9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4b9afa
{
Step s(m,0x4b9afa,3);
return s.ret(4);
}
}
Transfer fn_4ba400(Machine& m,u32 pc){
switch(pc){
case 0x4ba400:goto L4ba400;
case 0x4ba421:goto L4ba421;
case 0x4ba4a4:goto L4ba4a4;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba400:
// guest 0x4ba400
{
Step s(m,0x4ba400,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba401
{
Step s(m,0x4ba401,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba405
{
Step s(m,0x4ba405,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba406
{
Step s(m,0x4ba406,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba40a
{
Step s(m,0x4ba40a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba40b
{
Step s(m,0x4ba40b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4ba40d
{
Step s(m,0x4ba40d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba410
{
Step s(m,0x4ba410,2);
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
// guest 0x4ba412
{
Step s(m,0x4ba412,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba44a;
}
// guest 0x4ba414
{
Step s(m,0x4ba414,2);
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
// guest 0x4ba416
{
Step s(m,0x4ba416,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba44a;
}
// guest 0x4ba418
{
Step s(m,0x4ba418,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba41b
{
Step s(m,0x4ba41b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba41c
{
Step s(m,0x4ba41c,5);
return s.call(0x4ba400,0x629600,0x4ba421);
}
L4ba421:
// guest 0x4ba421
{
Step s(m,0x4ba421,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba424
{
Step s(m,0x4ba424,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba427
{
Step s(m,0x4ba427,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba42a
{
Step s(m,0x4ba42a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba431
{
Step s(m,0x4ba431,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4ba433
{
Step s(m,0x4ba433,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba436
{
Step s(m,0x4ba436,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba439
{
Step s(m,0x4ba439,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba43c
{
Step s(m,0x4ba43c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4ba43e
{
Step s(m,0x4ba43e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba442
{
Step s(m,0x4ba442,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba443
{
Step s(m,0x4ba443,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba444
{
Step s(m,0x4ba444,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4ba446
{
Step s(m,0x4ba446,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba447
{
Step s(m,0x4ba447,3);
return s.ret(12);
}
L4ba44a:
// guest 0x4ba44a
{
Step s(m,0x4ba44a,2);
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
// guest 0x4ba44c
{
Step s(m,0x4ba44c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba4a8;
}
// guest 0x4ba44e
{
Step s(m,0x4ba44e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4ba450:
// guest 0x4ba450
{
Step s(m,0x4ba450,4);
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
// guest 0x4ba454
{
Step s(m,0x4ba454,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4ba456
{
Step s(m,0x4ba456,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba497;
}
// guest 0x4ba458
{
Step s(m,0x4ba458,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba45b
{
Step s(m,0x4ba45b,4);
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
// guest 0x4ba45f
{
Step s(m,0x4ba45f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba47c;
}
// guest 0x4ba461
{
Step s(m,0x4ba461,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4ba463
{
Step s(m,0x4ba463,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba465
{
Step s(m,0x4ba465,4);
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
// guest 0x4ba469
{
Step s(m,0x4ba469,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba497;
}
// guest 0x4ba46b
{
Step s(m,0x4ba46b,2);
s.retire();
goto L4ba470;
}
L4ba470:
// guest 0x4ba470
{
Step s(m,0x4ba470,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4ba472
{
Step s(m,0x4ba472,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba474
{
Step s(m,0x4ba474,4);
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
// guest 0x4ba478
{
Step s(m,0x4ba478,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba470;
}
// guest 0x4ba47a
{
Step s(m,0x4ba47a,2);
s.retire();
goto L4ba497;
}
L4ba47c:
// guest 0x4ba47c
{
Step s(m,0x4ba47c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba47f
{
Step s(m,0x4ba47f,4);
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
// guest 0x4ba483
{
Step s(m,0x4ba483,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba495;
}
L4ba485:
// guest 0x4ba485
{
Step s(m,0x4ba485,3);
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
// guest 0x4ba488
{
Step s(m,0x4ba488,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba495;
}
// guest 0x4ba48a
{
Step s(m,0x4ba48a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4ba48c
{
Step s(m,0x4ba48c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba48f
{
Step s(m,0x4ba48f,4);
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
// guest 0x4ba493
{
Step s(m,0x4ba493,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba485;
}
L4ba495:
// guest 0x4ba495
{
Step s(m,0x4ba495,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L4ba497:
// guest 0x4ba497
{
Step s(m,0x4ba497,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba498
{
Step s(m,0x4ba498,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba49c
{
Step s(m,0x4ba49c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba49d
{
Step s(m,0x4ba49d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4ba49f
{
Step s(m,0x4ba49f,5);
return s.call(0x4ba400,0x4b9ec0,0x4ba4a4);
}
L4ba4a4:
// guest 0x4ba4a4
{
Step s(m,0x4ba4a4,2);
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
// guest 0x4ba4a6
{
Step s(m,0x4ba4a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba450;
}
L4ba4a8:
// guest 0x4ba4a8
{
Step s(m,0x4ba4a8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba4ac
{
Step s(m,0x4ba4ac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba4ad
{
Step s(m,0x4ba4ad,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4ba4af
{
Step s(m,0x4ba4af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba4b0
{
Step s(m,0x4ba4b0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba4b1
{
Step s(m,0x4ba4b1,3);
return s.ret(12);
}
}
Transfer fn_4ba550(Machine& m,u32 pc){
switch(pc){
case 0x4ba550:goto L4ba550;
case 0x4ba565:goto L4ba565;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba550:
// guest 0x4ba550
{
Step s(m,0x4ba550,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba554
{
Step s(m,0x4ba554,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba558
{
Step s(m,0x4ba558,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba559
{
Step s(m,0x4ba559,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba55a
{
Step s(m,0x4ba55a,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba55e
{
Step s(m,0x4ba55e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba55f
{
Step s(m,0x4ba55f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba560
{
Step s(m,0x4ba560,5);
return s.call(0x4ba550,0x4ba170,0x4ba565);
}
L4ba565:
// guest 0x4ba565
{
Step s(m,0x4ba565,3);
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
// guest 0x4ba568
{
Step s(m,0x4ba568,3);
return s.ret(8);
}
}
Transfer fn_4ba570(Machine& m,u32 pc){
switch(pc){
case 0x4ba570:goto L4ba570;
case 0x4ba58b:goto L4ba58b;
case 0x4ba594:goto L4ba594;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba570:
// guest 0x4ba570
{
Step s(m,0x4ba570,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba571
{
Step s(m,0x4ba571,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba572
{
Step s(m,0x4ba572,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4ba574
{
Step s(m,0x4ba574,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba577
{
Step s(m,0x4ba577,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4ba579
{
Step s(m,0x4ba579,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba597;
}
// guest 0x4ba57b
{
Step s(m,0x4ba57b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba57f
{
Step s(m,0x4ba57f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba582
{
Step s(m,0x4ba582,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba583
{
Step s(m,0x4ba583,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba584
{
Step s(m,0x4ba584,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba585
{
Step s(m,0x4ba585,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba586
{
Step s(m,0x4ba586,5);
return s.call(0x4ba570,0x4ba170,0x4ba58b);
}
L4ba58b:
// guest 0x4ba58b
{
Step s(m,0x4ba58b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba58e
{
Step s(m,0x4ba58e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba58f
{
Step s(m,0x4ba58f,5);
return s.call(0x4ba570,0x694fc6,0x4ba594);
}
L4ba594:
// guest 0x4ba594
{
Step s(m,0x4ba594,3);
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
L4ba597:
// guest 0x4ba597
{
Step s(m,0x4ba597,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba59e
{
Step s(m,0x4ba59e,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba5a5
{
Step s(m,0x4ba5a5,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba5ac
{
Step s(m,0x4ba5ac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba5ad
{
Step s(m,0x4ba5ad,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba5ae
{
Step s(m,0x4ba5ae,1);
return s.ret(0);
}
}
Transfer fn_4ba5b0(Machine& m,u32 pc){
switch(pc){
case 0x4ba5b0:goto L4ba5b0;
case 0x4ba5d8:goto L4ba5d8;
case 0x4ba5f2:goto L4ba5f2;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba5b0:
// guest 0x4ba5b0
{
Step s(m,0x4ba5b0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5b1
{
Step s(m,0x4ba5b1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5b2
{
Step s(m,0x4ba5b2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba5b6
{
Step s(m,0x4ba5b6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5b7
{
Step s(m,0x4ba5b7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba5bb
{
Step s(m,0x4ba5bb,2);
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
// guest 0x4ba5bd
{
Step s(m,0x4ba5bd,2);
s.put(20,4,s.reg(4,4));
s.retire();
}
// guest 0x4ba5bf
{
Step s(m,0x4ba5bf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba609;
}
// guest 0x4ba5c1
{
Step s(m,0x4ba5c1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5c2
{
Step s(m,0x4ba5c2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba5c5
{
Step s(m,0x4ba5c5,2);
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
// guest 0x4ba5c7
{
Step s(m,0x4ba5c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba5e2;
}
// guest 0x4ba5c9
{
Step s(m,0x4ba5c9,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L4ba5d0:
// guest 0x4ba5d0
{
Step s(m,0x4ba5d0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5d1
{
Step s(m,0x4ba5d1,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4ba5d3
{
Step s(m,0x4ba5d3,5);
return s.call(0x4ba5b0,0x4bb030,0x4ba5d8);
}
L4ba5d8:
// guest 0x4ba5d8
{
Step s(m,0x4ba5d8,3);
s.set_flag(512,carry(s.reg(28,4),0x60u,32));
s.set_flag(516,((s.reg(28,4)^0x60u^(s.reg(28,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x60u,32));
s.put(28,4,add(s.reg(28,4),0x60u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba5db
{
Step s(m,0x4ba5db,3);
s.set_flag(512,carry(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x60u,32));
s.put(24,4,add(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba5de
{
Step s(m,0x4ba5de,2);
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
// guest 0x4ba5e0
{
Step s(m,0x4ba5e0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba5d0;
}
L4ba5e2:
// guest 0x4ba5e2
{
Step s(m,0x4ba5e2,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba5e6
{
Step s(m,0x4ba5e6,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba5e9
{
Step s(m,0x4ba5e9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5ea
{
Step s(m,0x4ba5ea,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5eb
{
Step s(m,0x4ba5eb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5ec
{
Step s(m,0x4ba5ec,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba5ed
{
Step s(m,0x4ba5ed,5);
return s.call(0x4ba5b0,0x4ba170,0x4ba5f2);
}
L4ba5f2:
// guest 0x4ba5f2
{
Step s(m,0x4ba5f2,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba5f6
{
Step s(m,0x4ba5f6,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba5fa
{
Step s(m,0x4ba5fa,3);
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
// guest 0x4ba5fd
{
Step s(m,0x4ba5fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba5fe
{
Step s(m,0x4ba5fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba5ff
{
Step s(m,0x4ba5ff,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba602
{
Step s(m,0x4ba602,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba603
{
Step s(m,0x4ba603,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4ba605
{
Step s(m,0x4ba605,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4ba606
{
Step s(m,0x4ba606,3);
return s.ret(12);
}
L4ba609:
// guest 0x4ba609
{
Step s(m,0x4ba609,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba60d
{
Step s(m,0x4ba60d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba60e
{
Step s(m,0x4ba60e,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4ba610
{
Step s(m,0x4ba610,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba611
{
Step s(m,0x4ba611,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4ba612
{
Step s(m,0x4ba612,3);
return s.ret(12);
}
}
Transfer fn_4ba700(Machine& m,u32 pc){
switch(pc){
case 0x4ba700:goto L4ba700;
case 0x4ba717:goto L4ba717;
case 0x4ba720:goto L4ba720;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba700:
// guest 0x4ba700
{
Step s(m,0x4ba700,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba701
{
Step s(m,0x4ba701,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba702
{
Step s(m,0x4ba702,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4ba704
{
Step s(m,0x4ba704,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba707
{
Step s(m,0x4ba707,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4ba709
{
Step s(m,0x4ba709,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba70a
{
Step s(m,0x4ba70a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba70b
{
Step s(m,0x4ba70b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba70f
{
Step s(m,0x4ba70f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba710
{
Step s(m,0x4ba710,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4ba712
{
Step s(m,0x4ba712,5);
return s.call(0x4ba700,0x4ba400,0x4ba717);
}
L4ba717:
// guest 0x4ba717
{
Step s(m,0x4ba717,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba71a
{
Step s(m,0x4ba71a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba71b
{
Step s(m,0x4ba71b,5);
return s.call(0x4ba700,0x694fc6,0x4ba720);
}
L4ba720:
// guest 0x4ba720
{
Step s(m,0x4ba720,3);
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
// guest 0x4ba723
{
Step s(m,0x4ba723,2);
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
// guest 0x4ba725
{
Step s(m,0x4ba725,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba728
{
Step s(m,0x4ba728,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba72b
{
Step s(m,0x4ba72b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba72c
{
Step s(m,0x4ba72c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba72d
{
Step s(m,0x4ba72d,1);
return s.ret(0);
}
}
Transfer fn_4ba7f0(Machine& m,u32 pc){
switch(pc){
case 0x4ba7f0:goto L4ba7f0;
case 0x4ba840:goto L4ba840;
case 0x4ba85a:goto L4ba85a;
default: throw Fault{Stop::unknown_pc,pc};
}
L4ba7f0:
// guest 0x4ba7f0
{
Step s(m,0x4ba7f0,3);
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
// guest 0x4ba7f3
{
Step s(m,0x4ba7f3,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba7f7
{
Step s(m,0x4ba7f7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba7fa
{
Step s(m,0x4ba7fa,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba7fb
{
Step s(m,0x4ba7fb,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x4ba7fd
{
Step s(m,0x4ba7fd,2);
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
// guest 0x4ba7ff
{
Step s(m,0x4ba7ff,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba803
{
Step s(m,0x4ba803,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba807
{
Step s(m,0x4ba807,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba8ee;
}
// guest 0x4ba80d
{
Step s(m,0x4ba80d,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba80e
{
Step s(m,0x4ba80e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba80f
{
Step s(m,0x4ba80f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L4ba810:
// guest 0x4ba810
{
Step s(m,0x4ba810,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4ba813
{
Step s(m,0x4ba813,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(20,4),t2,32));
s.set_flag(516,((s.reg(20,4)^t2^(s.reg(20,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(20,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4ba816
{
Step s(m,0x4ba816,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba81a
{
Step s(m,0x4ba81a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba886;
}
// guest 0x4ba81c
{
Step s(m,0x4ba81c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x60u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x4ba81f
{
Step s(m,0x4ba81f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L4ba823:
// guest 0x4ba823
{
Step s(m,0x4ba823,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xffffffa8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba826
{
Step s(m,0x4ba826,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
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
// guest 0x4ba829
{
Step s(m,0x4ba829,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba873;
}
// guest 0x4ba82b
{
Step s(m,0x4ba82b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba82e
{
Step s(m,0x4ba82e,2);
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
// guest 0x4ba830
{
Step s(m,0x4ba830,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x4ba833
{
Step s(m,0x4ba833,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba847;
}
// guest 0x4ba835
{
Step s(m,0x4ba835,2);
s.set_flag(512,less(s.reg(20,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(24,4)^(s.reg(20,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(24,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L4ba837:
// guest 0x4ba837
{
Step s(m,0x4ba837,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba838
{
Step s(m,0x4ba838,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba83b
{
Step s(m,0x4ba83b,5);
return s.call(0x4ba7f0,0x4bb030,0x4ba840);
}
L4ba840:
// guest 0x4ba840
{
Step s(m,0x4ba840,3);
s.set_flag(512,carry(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x60u,32));
s.put(24,4,add(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba843
{
Step s(m,0x4ba843,2);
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
// guest 0x4ba845
{
Step s(m,0x4ba845,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba837;
}
L4ba847:
// guest 0x4ba847
{
Step s(m,0x4ba847,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba84b
{
Step s(m,0x4ba84b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba84e
{
Step s(m,0x4ba84e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba84f
{
Step s(m,0x4ba84f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba850
{
Step s(m,0x4ba850,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba851
{
Step s(m,0x4ba851,3);
s.set_flag(512,carry(s.reg(0,4),0xffffffa0u,32));
s.set_flag(516,((s.reg(0,4)^0xffffffa0u^(s.reg(0,4)+0xffffffa0u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0xffffffa0u,32));
s.put(0,4,add(s.reg(0,4),0xffffffa0u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba854
{
Step s(m,0x4ba854,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4ba855
{
Step s(m,0x4ba855,5);
return s.call(0x4ba7f0,0x4ba170,0x4ba85a);
}
L4ba85a:
// guest 0x4ba85a
{
Step s(m,0x4ba85a,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4ba85e
{
Step s(m,0x4ba85e,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba862
{
Step s(m,0x4ba862,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4ba866
{
Step s(m,0x4ba866,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba86a
{
Step s(m,0x4ba86a,3);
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
// guest 0x4ba86d
{
Step s(m,0x4ba86d,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0xffffffa0u,32));
s.set_flag(516,((t1^0xffffffa0u^(t1+0xffffffa0u))>>4)&1);
s.set_flag(523,scarry(t1,0xffffffa0u,32));
[[maybe_unused]] const Word t4=add(t1,0xffffffa0u,32);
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
// guest 0x4ba871
{
Step s(m,0x4ba871,2);
s.retire();
goto L4ba881;
}
L4ba873:
// guest 0x4ba873
{
Step s(m,0x4ba873,3);
s.set_flag(512,carry(s.reg(20,4),0x60u,32));
s.set_flag(516,((s.reg(20,4)^0x60u^(s.reg(20,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),0x60u,32));
s.put(20,4,add(s.reg(20,4),0x60u,32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba876
{
Step s(m,0x4ba876,3);
s.set_flag(512,carry(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x60u,32));
s.put(24,4,add(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4ba879
{
Step s(m,0x4ba879,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba87d
{
Step s(m,0x4ba87d,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L4ba881:
// guest 0x4ba881
{
Step s(m,0x4ba881,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(20,4),t2,32));
s.set_flag(516,((s.reg(20,4)^t2^(s.reg(20,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(20,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4ba884
{
Step s(m,0x4ba884,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba823;
}
L4ba886:
// guest 0x4ba886
{
Step s(m,0x4ba886,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x11u,32);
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
// guest 0x4ba88a
{
Step s(m,0x4ba88a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba8de;
}
// guest 0x4ba88c
{
Step s(m,0x4ba88c,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba88f
{
Step s(m,0x4ba88f,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x11u,32);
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
// guest 0x4ba893
{
Step s(m,0x4ba893,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba8b0;
}
// guest 0x4ba895
{
Step s(m,0x4ba895,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba897
{
Step s(m,0x4ba897,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4ba89b
{
Step s(m,0x4ba89b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba8aa;
}
// guest 0x4ba89d
{
Step s(m,0x4ba89d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L4ba8a0:
// guest 0x4ba8a0
{
Step s(m,0x4ba8a0,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x4ba8a2
{
Step s(m,0x4ba8a2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4ba8a4
{
Step s(m,0x4ba8a4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4ba8a8
{
Step s(m,0x4ba8a8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba8a0;
}
L4ba8aa:
// guest 0x4ba8aa
{
Step s(m,0x4ba8aa,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba8ae
{
Step s(m,0x4ba8ae,2);
s.retire();
goto L4ba8da;
}
L4ba8b0:
// guest 0x4ba8b0
{
Step s(m,0x4ba8b0,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba8b3
{
Step s(m,0x4ba8b3,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4ba8b7
{
Step s(m,0x4ba8b7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba8d6;
}
// guest 0x4ba8b9
{
Step s(m,0x4ba8b9,2);
s.retire();
goto L4ba8c4;
}
L4ba8c0:
// guest 0x4ba8c0
{
Step s(m,0x4ba8c0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
L4ba8c4:
// guest 0x4ba8c4
{
Step s(m,0x4ba8c4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x4ba8c7
{
Step s(m,0x4ba8c7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba8d6;
}
// guest 0x4ba8c9
{
Step s(m,0x4ba8c9,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4ba8cd
{
Step s(m,0x4ba8cd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4ba8d0
{
Step s(m,0x4ba8d0,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x11u,32);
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
// guest 0x4ba8d4
{
Step s(m,0x4ba8d4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4ba8c0;
}
L4ba8d6:
// guest 0x4ba8d6
{
Step s(m,0x4ba8d6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L4ba8da:
// guest 0x4ba8da
{
Step s(m,0x4ba8da,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
L4ba8de:
// guest 0x4ba8de
{
Step s(m,0x4ba8de,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4ba8e2
{
Step s(m,0x4ba8e2,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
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
// guest 0x4ba8e5
{
Step s(m,0x4ba8e5,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4ba810;
}
// guest 0x4ba8eb
{
Step s(m,0x4ba8eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4ba8ec
{
Step s(m,0x4ba8ec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4ba8ed
{
Step s(m,0x4ba8ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L4ba8ee:
// guest 0x4ba8ee
{
Step s(m,0x4ba8ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4ba8ef
{
Step s(m,0x4ba8ef,3);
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
// guest 0x4ba8f2
{
Step s(m,0x4ba8f2,3);
return s.ret(4);
}
}
Transfer fn_4bae30(Machine& m,u32 pc){
switch(pc){
case 0x4bae30:goto L4bae30;
case 0x4bae53:goto L4bae53;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bae30:
// guest 0x4bae30
{
Step s(m,0x4bae30,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae31
{
Step s(m,0x4bae31,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bae35
{
Step s(m,0x4bae35,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x4bae39
{
Step s(m,0x4bae39,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4bae3c
{
Step s(m,0x4bae3c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae3d
{
Step s(m,0x4bae3d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bae41
{
Step s(m,0x4bae41,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae42
{
Step s(m,0x4bae42,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bae46
{
Step s(m,0x4bae46,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae47
{
Step s(m,0x4bae47,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bae4b
{
Step s(m,0x4bae4b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae4c
{
Step s(m,0x4bae4c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae4d
{
Step s(m,0x4bae4d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae4e
{
Step s(m,0x4bae4e,5);
return s.call(0x4bae30,0x4babc0,0x4bae53);
}
L4bae53:
// guest 0x4bae53
{
Step s(m,0x4bae53,3);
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
// guest 0x4bae56
{
Step s(m,0x4bae56,3);
return s.ret(12);
}
}
Transfer fn_4bae60(Machine& m,u32 pc){
switch(pc){
case 0x4bae60:goto L4bae60;
case 0x4bae87:goto L4bae87;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bae60:
// guest 0x4bae60
{
Step s(m,0x4bae60,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae61
{
Step s(m,0x4bae61,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bae65
{
Step s(m,0x4bae65,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae66
{
Step s(m,0x4bae66,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4bae6a
{
Step s(m,0x4bae6a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae6b
{
Step s(m,0x4bae6b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bae6f
{
Step s(m,0x4bae6f,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bae74
{
Step s(m,0x4bae74,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bae78
{
Step s(m,0x4bae78,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae79
{
Step s(m,0x4bae79,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bae7d
{
Step s(m,0x4bae7d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae7e
{
Step s(m,0x4bae7e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae7f
{
Step s(m,0x4bae7f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae80
{
Step s(m,0x4bae80,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae81
{
Step s(m,0x4bae81,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bae82
{
Step s(m,0x4bae82,5);
return s.call(0x4bae60,0x4bad90,0x4bae87);
}
L4bae87:
// guest 0x4bae87
{
Step s(m,0x4bae87,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bae8a
{
Step s(m,0x4bae8a,3);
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
// guest 0x4bae8d
{
Step s(m,0x4bae8d,3);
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
// guest 0x4bae90
{
Step s(m,0x4bae90,2);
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
// guest 0x4bae92
{
Step s(m,0x4bae92,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bae93
{
Step s(m,0x4bae93,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bae94
{
Step s(m,0x4bae94,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bae95
{
Step s(m,0x4bae95,3);
return s.ret(12);
}
}
Transfer fn_4baea0(Machine& m,u32 pc){
switch(pc){
case 0x4baea0:goto L4baea0;
case 0x4baee6:goto L4baee6;
case 0x4baf1f:goto L4baf1f;
case 0x4baf2f:goto L4baf2f;
case 0x4bafa2:goto L4bafa2;
case 0x4bafb5:goto L4bafb5;
case 0x4bafc8:goto L4bafc8;
case 0x4bafe4:goto L4bafe4;
case 0x4bafed:goto L4bafed;
case 0x4baff7:goto L4baff7;
case 0x4bafff:goto L4bafff;
case 0x4bb016:goto L4bb016;
default: throw Fault{Stop::unknown_pc,pc};
}
L4baea0:
// guest 0x4baea0
{
Step s(m,0x4baea0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baea1
{
Step s(m,0x4baea1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4baea5
{
Step s(m,0x4baea5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baea6
{
Step s(m,0x4baea6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4baea8
{
Step s(m,0x4baea8,2);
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
// guest 0x4baeaa
{
Step s(m,0x4baeaa,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb01b;
}
// guest 0x4baeb0
{
Step s(m,0x4baeb0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baeb3
{
Step s(m,0x4baeb3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4baeb5
{
Step s(m,0x4baeb5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baeb6
{
Step s(m,0x4baeb6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4baed2;
}
// guest 0x4baeb8
{
Step s(m,0x4baeb8,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4baebb
{
Step s(m,0x4baebb,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4baebd
{
Step s(m,0x4baebd,2);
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
// guest 0x4baebf
{
Step s(m,0x4baebf,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4baec4
{
Step s(m,0x4baec4,2);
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
// guest 0x4baec6
{
Step s(m,0x4baec6,3);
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
// guest 0x4baec9
{
Step s(m,0x4baec9,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x4baecb
{
Step s(m,0x4baecb,3);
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
// guest 0x4baece
{
Step s(m,0x4baece,2);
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
// guest 0x4baed0
{
Step s(m,0x4baed0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4baeee;
}
L4baed2:
// guest 0x4baed2
{
Step s(m,0x4baed2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baed5
{
Step s(m,0x4baed5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4baed8
{
Step s(m,0x4baed8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baed9
{
Step s(m,0x4baed9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baeda
{
Step s(m,0x4baeda,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4baede
{
Step s(m,0x4baede,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baedf
{
Step s(m,0x4baedf,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4baee1
{
Step s(m,0x4baee1,5);
return s.call(0x4baea0,0x4ba5b0,0x4baee6);
}
L4baee6:
// guest 0x4baee6
{
Step s(m,0x4baee6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4baee7
{
Step s(m,0x4baee7,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4baee9
{
Step s(m,0x4baee9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4baeea
{
Step s(m,0x4baeea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4baeeb
{
Step s(m,0x4baeeb,3);
return s.ret(4);
}
L4baeee:
// guest 0x4baeee
{
Step s(m,0x4baeee,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baeef
{
Step s(m,0x4baeef,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4baef2
{
Step s(m,0x4baef2,2);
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
// guest 0x4baef4
{
Step s(m,0x4baef4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4baefa;
}
// guest 0x4baef6
{
Step s(m,0x4baef6,2);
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
// guest 0x4baef8
{
Step s(m,0x4baef8,2);
s.retire();
goto L4baf10;
}
L4baefa:
// guest 0x4baefa
{
Step s(m,0x4baefa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4baefd
{
Step s(m,0x4baefd,2);
s.set_flag(512,less(s.reg(8,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(12,4)^(s.reg(8,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(12,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4baeff
{
Step s(m,0x4baeff,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4baf04
{
Step s(m,0x4baf04,2);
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
// guest 0x4baf06
{
Step s(m,0x4baf06,3);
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
// guest 0x4baf09
{
Step s(m,0x4baf09,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4baf0b
{
Step s(m,0x4baf0b,3);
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
// guest 0x4baf0e
{
Step s(m,0x4baf0e,2);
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
L4baf10:
// guest 0x4baf10
{
Step s(m,0x4baf10,2);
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
// guest 0x4baf12
{
Step s(m,0x4baf12,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L4baf79;
}
// guest 0x4baf14
{
Step s(m,0x4baf14,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baf17
{
Step s(m,0x4baf17,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf18
{
Step s(m,0x4baf18,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf19
{
Step s(m,0x4baf19,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf1a
{
Step s(m,0x4baf1a,5);
return s.call(0x4baea0,0x4b9540,0x4baf1f);
}
L4baf1f:
// guest 0x4baf1f
{
Step s(m,0x4baf1f,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4baf23
{
Step s(m,0x4baf23,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4baf26
{
Step s(m,0x4baf26,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf27
{
Step s(m,0x4baf27,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf28
{
Step s(m,0x4baf28,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf29
{
Step s(m,0x4baf29,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baf2a
{
Step s(m,0x4baf2a,5);
return s.call(0x4baea0,0x4ba170,0x4baf2f);
}
L4baf2f:
// guest 0x4baf2f
{
Step s(m,0x4baf2f,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baf32
{
Step s(m,0x4baf32,3);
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
// guest 0x4baf35
{
Step s(m,0x4baf35,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4baf37
{
Step s(m,0x4baf37,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4baf4e;
}
// guest 0x4baf39
{
Step s(m,0x4baf39,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baf3c
{
Step s(m,0x4baf3c,3);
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
// guest 0x4baf3f
{
Step s(m,0x4baf3f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(s.reg(0,4),t1,32));
s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)+t1))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),t1,32));
s.put(0,4,add(s.reg(0,4),t1,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x4baf42
{
Step s(m,0x4baf42,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4baf43
{
Step s(m,0x4baf43,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4baf46
{
Step s(m,0x4baf46,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4baf47
{
Step s(m,0x4baf47,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4baf49
{
Step s(m,0x4baf49,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4baf4a
{
Step s(m,0x4baf4a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4baf4b
{
Step s(m,0x4baf4b,3);
return s.ret(4);
}
L4baf4e:
// guest 0x4baf4e
{
Step s(m,0x4baf4e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4baf51
{
Step s(m,0x4baf51,2);
s.set_flag(512,less(s.reg(20,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(0,4)^(s.reg(20,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(0,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4baf53
{
Step s(m,0x4baf53,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4baf58
{
Step s(m,0x4baf58,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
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
// guest 0x4baf5a
{
Step s(m,0x4baf5a,3);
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
// guest 0x4baf5d
{
Step s(m,0x4baf5d,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4baf5f
{
Step s(m,0x4baf5f,3);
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
// guest 0x4baf62
{
Step s(m,0x4baf62,2);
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
// guest 0x4baf64
{
Step s(m,0x4baf64,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4baf67
{
Step s(m,0x4baf67,3);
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
// guest 0x4baf6a
{
Step s(m,0x4baf6a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(s.reg(0,4),t1,32));
s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)+t1))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),t1,32));
s.put(0,4,add(s.reg(0,4),t1,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x4baf6d
{
Step s(m,0x4baf6d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4baf6e
{
Step s(m,0x4baf6e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4baf71
{
Step s(m,0x4baf71,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4baf72
{
Step s(m,0x4baf72,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4baf74
{
Step s(m,0x4baf74,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4baf75
{
Step s(m,0x4baf75,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4baf76
{
Step s(m,0x4baf76,3);
return s.ret(4);
}
L4baf79:
// guest 0x4baf79
{
Step s(m,0x4baf79,2);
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
// guest 0x4baf7b
{
Step s(m,0x4baf7b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4baf81;
}
// guest 0x4baf7d
{
Step s(m,0x4baf7d,2);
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
// guest 0x4baf7f
{
Step s(m,0x4baf7f,2);
s.retire();
goto L4baf97;
}
L4baf81:
// guest 0x4baf81
{
Step s(m,0x4baf81,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4baf84
{
Step s(m,0x4baf84,2);
s.set_flag(512,less(s.reg(8,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(12,4)^(s.reg(8,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(12,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4baf86
{
Step s(m,0x4baf86,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4baf8b
{
Step s(m,0x4baf8b,2);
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
// guest 0x4baf8d
{
Step s(m,0x4baf8d,3);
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
// guest 0x4baf90
{
Step s(m,0x4baf90,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4baf92
{
Step s(m,0x4baf92,3);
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
// guest 0x4baf95
{
Step s(m,0x4baf95,2);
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
L4baf97:
// guest 0x4baf97
{
Step s(m,0x4baf97,2);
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
// guest 0x4baf99
{
Step s(m,0x4baf99,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L4bafd4;
}
// guest 0x4baf9b
{
Step s(m,0x4baf9b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4baf9d
{
Step s(m,0x4baf9d,5);
return s.call(0x4baea0,0x4b9400,0x4bafa2);
}
L4bafa2:
// guest 0x4bafa2
{
Step s(m,0x4bafa2,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bafa5
{
Step s(m,0x4bafa5,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bafa8
{
Step s(m,0x4bafa8,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.put(28,4,shl(s.reg(28,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(28,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(28,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(28,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(28,4),0xffu,32);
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
// guest 0x4bafab
{
Step s(m,0x4bafab,2);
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
// guest 0x4bafad
{
Step s(m,0x4bafad,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafae
{
Step s(m,0x4bafae,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafaf
{
Step s(m,0x4bafaf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafb0
{
Step s(m,0x4bafb0,5);
return s.call(0x4baea0,0x4b9540,0x4bafb5);
}
L4bafb5:
// guest 0x4bafb5
{
Step s(m,0x4bafb5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bafb8
{
Step s(m,0x4bafb8,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bafbb
{
Step s(m,0x4bafbb,3);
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
// guest 0x4bafbe
{
Step s(m,0x4bafbe,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafbf
{
Step s(m,0x4bafbf,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafc0
{
Step s(m,0x4bafc0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafc1
{
Step s(m,0x4bafc1,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bafc3
{
Step s(m,0x4bafc3,5);
return s.call(0x4baea0,0x4bae30,0x4bafc8);
}
L4bafc8:
// guest 0x4bafc8
{
Step s(m,0x4bafc8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4bafc9
{
Step s(m,0x4bafc9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bafcc
{
Step s(m,0x4bafcc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bafcd
{
Step s(m,0x4bafcd,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bafcf
{
Step s(m,0x4bafcf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bafd0
{
Step s(m,0x4bafd0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4bafd1
{
Step s(m,0x4bafd1,3);
return s.ret(4);
}
L4bafd4:
// guest 0x4bafd4
{
Step s(m,0x4bafd4,2);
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
// guest 0x4bafd6
{
Step s(m,0x4bafd6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4baff0;
}
// guest 0x4bafd8
{
Step s(m,0x4bafd8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bafdb
{
Step s(m,0x4bafdb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafdc
{
Step s(m,0x4bafdc,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafdd
{
Step s(m,0x4bafdd,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bafdf
{
Step s(m,0x4bafdf,5);
return s.call(0x4baea0,0x4ba550,0x4bafe4);
}
L4bafe4:
// guest 0x4bafe4
{
Step s(m,0x4bafe4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bafe7
{
Step s(m,0x4bafe7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bafe8
{
Step s(m,0x4bafe8,5);
return s.call(0x4baea0,0x694fc6,0x4bafed);
}
L4bafed:
// guest 0x4bafed
{
Step s(m,0x4bafed,3);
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
L4baff0:
// guest 0x4baff0
{
Step s(m,0x4baff0,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x4baff2
{
Step s(m,0x4baff2,5);
return s.call(0x4baea0,0x4b9400,0x4baff7);
}
L4baff7:
// guest 0x4baff7
{
Step s(m,0x4baff7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4baff8
{
Step s(m,0x4baff8,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4baffa
{
Step s(m,0x4baffa,5);
return s.call(0x4baea0,0x4b9570,0x4bafff);
}
L4bafff:
// guest 0x4bafff
{
Step s(m,0x4bafff,2);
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
// guest 0x4bb001
{
Step s(m,0x4bb001,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb019;
}
// guest 0x4bb003
{
Step s(m,0x4bb003,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb006
{
Step s(m,0x4bb006,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb009
{
Step s(m,0x4bb009,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb00c
{
Step s(m,0x4bb00c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb00d
{
Step s(m,0x4bb00d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb00e
{
Step s(m,0x4bb00e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb00f
{
Step s(m,0x4bb00f,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bb011
{
Step s(m,0x4bb011,5);
return s.call(0x4baea0,0x4bae30,0x4bb016);
}
L4bb016:
// guest 0x4bb016
{
Step s(m,0x4bb016,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L4bb019:
// guest 0x4bb019
{
Step s(m,0x4bb019,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4bb01a
{
Step s(m,0x4bb01a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L4bb01b:
// guest 0x4bb01b
{
Step s(m,0x4bb01b,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bb01d
{
Step s(m,0x4bb01d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb01e
{
Step s(m,0x4bb01e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4bb01f
{
Step s(m,0x4bb01f,3);
return s.ret(4);
}
}
Transfer fn_4bb0b0(Machine& m,u32 pc){
switch(pc){
case 0x4bb0b0:goto L4bb0b0;
case 0x4bb0cb:goto L4bb0cb;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb0b0:
// guest 0x4bb0b0
{
Step s(m,0x4bb0b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0b1
{
Step s(m,0x4bb0b1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb0b5
{
Step s(m,0x4bb0b5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0b6
{
Step s(m,0x4bb0b6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb0ba
{
Step s(m,0x4bb0ba,2);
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
// guest 0x4bb0bc
{
Step s(m,0x4bb0bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb0d3;
}
// guest 0x4bb0be
{
Step s(m,0x4bb0be,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0bf
{
Step s(m,0x4bb0bf,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
L4bb0c3:
// guest 0x4bb0c3
{
Step s(m,0x4bb0c3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0c4
{
Step s(m,0x4bb0c4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bb0c6
{
Step s(m,0x4bb0c6,5);
return s.call(0x4bb0b0,0x4bb030,0x4bb0cb);
}
L4bb0cb:
// guest 0x4bb0cb
{
Step s(m,0x4bb0cb,3);
s.set_flag(512,carry(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x60u,32));
s.put(24,4,add(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4bb0ce
{
Step s(m,0x4bb0ce,2);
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
// guest 0x4bb0d0
{
Step s(m,0x4bb0d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb0c3;
}
// guest 0x4bb0d2
{
Step s(m,0x4bb0d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L4bb0d3:
// guest 0x4bb0d3
{
Step s(m,0x4bb0d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb0d4
{
Step s(m,0x4bb0d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb0d5
{
Step s(m,0x4bb0d5,1);
return s.ret(0);
}
}
Transfer fn_4bb0e0(Machine& m,u32 pc){
switch(pc){
case 0x4bb0e0:goto L4bb0e0;
case 0x4bb101:goto L4bb101;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb0e0:
// guest 0x4bb0e0
{
Step s(m,0x4bb0e0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0e1
{
Step s(m,0x4bb0e1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4bb0e5
{
Step s(m,0x4bb0e5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0e6
{
Step s(m,0x4bb0e6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb0ea
{
Step s(m,0x4bb0ea,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x4bb0ec
{
Step s(m,0x4bb0ec,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0ed
{
Step s(m,0x4bb0ed,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb0f1
{
Step s(m,0x4bb0f1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb105;
}
L4bb0f3:
// guest 0x4bb0f3
{
Step s(m,0x4bb0f3,3);
s.set_flag(512,less(s.reg(24,4),0x60u,32));
s.set_flag(516,((s.reg(24,4)^0x60u^(s.reg(24,4)-0x60u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x60u,32));
s.put(24,4,sub(s.reg(24,4),0x60u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4bb0f6
{
Step s(m,0x4bb0f6,3);
s.set_flag(512,less(s.reg(28,4),0x60u,32));
s.set_flag(516,((s.reg(28,4)^0x60u^(s.reg(28,4)-0x60u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x60u,32));
s.put(28,4,sub(s.reg(28,4),0x60u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4bb0f9
{
Step s(m,0x4bb0f9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb0fa
{
Step s(m,0x4bb0fa,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4bb0fc
{
Step s(m,0x4bb0fc,5);
return s.call(0x4bb0e0,0x4bb030,0x4bb101);
}
L4bb101:
// guest 0x4bb101
{
Step s(m,0x4bb101,2);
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
// guest 0x4bb103
{
Step s(m,0x4bb103,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb0f3;
}
L4bb105:
// guest 0x4bb105
{
Step s(m,0x4bb105,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x4bb107
{
Step s(m,0x4bb107,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb108
{
Step s(m,0x4bb108,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb109
{
Step s(m,0x4bb109,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4bb10a
{
Step s(m,0x4bb10a,1);
return s.ret(0);
}
}
Transfer fn_4bb420(Machine& m,u32 pc){
switch(pc){
case 0x4bb420:goto L4bb420;
case 0x4bb470:goto L4bb470;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb420:
// guest 0x4bb420
{
Step s(m,0x4bb420,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb421
{
Step s(m,0x4bb421,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4bb425
{
Step s(m,0x4bb425,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb426
{
Step s(m,0x4bb426,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb427
{
Step s(m,0x4bb427,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x4bb429
{
Step s(m,0x4bb429,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb42c
{
Step s(m,0x4bb42c,2);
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
// guest 0x4bb42e
{
Step s(m,0x4bb42e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb448;
}
// guest 0x4bb430
{
Step s(m,0x4bb430,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb433
{
Step s(m,0x4bb433,2);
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
// guest 0x4bb435
{
Step s(m,0x4bb435,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4bb43a
{
Step s(m,0x4bb43a,2);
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
// guest 0x4bb43c
{
Step s(m,0x4bb43c,3);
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
// guest 0x4bb43f
{
Step s(m,0x4bb43f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4bb441
{
Step s(m,0x4bb441,3);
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
// guest 0x4bb444
{
Step s(m,0x4bb444,2);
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
// guest 0x4bb446
{
Step s(m,0x4bb446,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb44c;
}
L4bb448:
// guest 0x4bb448
{
Step s(m,0x4bb448,2);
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
// guest 0x4bb44a
{
Step s(m,0x4bb44a,2);
s.retire();
goto L4bb461;
}
L4bb44c:
// guest 0x4bb44c
{
Step s(m,0x4bb44c,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x4bb44e
{
Step s(m,0x4bb44e,2);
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
// guest 0x4bb450
{
Step s(m,0x4bb450,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4bb455
{
Step s(m,0x4bb455,2);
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
// guest 0x4bb457
{
Step s(m,0x4bb457,3);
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
// guest 0x4bb45a
{
Step s(m,0x4bb45a,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x4bb45c
{
Step s(m,0x4bb45c,3);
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
// guest 0x4bb45f
{
Step s(m,0x4bb45f,2);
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
L4bb461:
// guest 0x4bb461
{
Step s(m,0x4bb461,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb465
{
Step s(m,0x4bb465,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb466
{
Step s(m,0x4bb466,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb468
{
Step s(m,0x4bb468,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb469
{
Step s(m,0x4bb469,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4bb46b
{
Step s(m,0x4bb46b,5);
return s.call(0x4bb420,0x4bb110,0x4bb470);
}
L4bb470:
// guest 0x4bb470
{
Step s(m,0x4bb470,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb474
{
Step s(m,0x4bb474,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb477
{
Step s(m,0x4bb477,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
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
// guest 0x4bb47a
{
Step s(m,0x4bb47a,3);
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
// guest 0x4bb47d
{
Step s(m,0x4bb47d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb47e
{
Step s(m,0x4bb47e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb47f
{
Step s(m,0x4bb47f,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4bb481
{
Step s(m,0x4bb481,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4bb482
{
Step s(m,0x4bb482,3);
return s.ret(12);
}
}
Transfer fn_4bb490(Machine& m,u32 pc){
switch(pc){
case 0x4bb490:goto L4bb490;
case 0x4bb4f4:goto L4bb4f4;
case 0x4bb518:goto L4bb518;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb490:
// guest 0x4bb490
{
Step s(m,0x4bb490,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb491
{
Step s(m,0x4bb491,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb492
{
Step s(m,0x4bb492,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bb494
{
Step s(m,0x4bb494,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb495
{
Step s(m,0x4bb495,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb498
{
Step s(m,0x4bb498,2);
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
// guest 0x4bb49a
{
Step s(m,0x4bb49a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb4a0;
}
// guest 0x4bb49c
{
Step s(m,0x4bb49c,2);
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
// guest 0x4bb49e
{
Step s(m,0x4bb49e,2);
s.retire();
goto L4bb4b6;
}
L4bb4a0:
// guest 0x4bb4a0
{
Step s(m,0x4bb4a0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb4a3
{
Step s(m,0x4bb4a3,2);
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
// guest 0x4bb4a5
{
Step s(m,0x4bb4a5,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4bb4aa
{
Step s(m,0x4bb4aa,2);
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
// guest 0x4bb4ac
{
Step s(m,0x4bb4ac,3);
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
// guest 0x4bb4af
{
Step s(m,0x4bb4af,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x4bb4b1
{
Step s(m,0x4bb4b1,3);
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
// guest 0x4bb4b4
{
Step s(m,0x4bb4b4,2);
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
L4bb4b6:
// guest 0x4bb4b6
{
Step s(m,0x4bb4b6,2);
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
// guest 0x4bb4b8
{
Step s(m,0x4bb4b8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb503;
}
// guest 0x4bb4ba
{
Step s(m,0x4bb4ba,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb4bd
{
Step s(m,0x4bb4bd,2);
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
// guest 0x4bb4bf
{
Step s(m,0x4bb4bf,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x4bb4c4
{
Step s(m,0x4bb4c4,2);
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
// guest 0x4bb4c6
{
Step s(m,0x4bb4c6,3);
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
// guest 0x4bb4c9
{
Step s(m,0x4bb4c9,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x4bb4cb
{
Step s(m,0x4bb4cb,3);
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
// guest 0x4bb4ce
{
Step s(m,0x4bb4ce,2);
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
// guest 0x4bb4d0
{
Step s(m,0x4bb4d0,2);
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
// guest 0x4bb4d2
{
Step s(m,0x4bb4d2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb503;
}
// guest 0x4bb4d4
{
Step s(m,0x4bb4d4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb4d8
{
Step s(m,0x4bb4d8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb4dc
{
Step s(m,0x4bb4dc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb4df
{
Step s(m,0x4bb4df,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb4e4
{
Step s(m,0x4bb4e4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb4e8
{
Step s(m,0x4bb4e8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4e9
{
Step s(m,0x4bb4e9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4ea
{
Step s(m,0x4bb4ea,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4eb
{
Step s(m,0x4bb4eb,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4ec
{
Step s(m,0x4bb4ec,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4ee
{
Step s(m,0x4bb4ee,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb4ef
{
Step s(m,0x4bb4ef,5);
return s.call(0x4bb490,0x4bad90,0x4bb4f4);
}
L4bb4f4:
// guest 0x4bb4f4
{
Step s(m,0x4bb4f4,3);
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
// guest 0x4bb4f7
{
Step s(m,0x4bb4f7,3);
s.set_flag(512,carry(s.reg(28,4),0x60u,32));
s.set_flag(516,((s.reg(28,4)^0x60u^(s.reg(28,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x60u,32));
s.put(28,4,add(s.reg(28,4),0x60u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4bb4fa
{
Step s(m,0x4bb4fa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bb4fd
{
Step s(m,0x4bb4fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb4fe
{
Step s(m,0x4bb4fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb4ff
{
Step s(m,0x4bb4ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb500
{
Step s(m,0x4bb500,3);
return s.ret(4);
}
L4bb503:
// guest 0x4bb503
{
Step s(m,0x4bb503,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb507
{
Step s(m,0x4bb507,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb50a
{
Step s(m,0x4bb50a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb50b
{
Step s(m,0x4bb50b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb50c
{
Step s(m,0x4bb50c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4bb510
{
Step s(m,0x4bb510,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb511
{
Step s(m,0x4bb511,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bb513
{
Step s(m,0x4bb513,5);
return s.call(0x4bb490,0x4bb420,0x4bb518);
}
L4bb518:
// guest 0x4bb518
{
Step s(m,0x4bb518,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bb519
{
Step s(m,0x4bb519,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb51a
{
Step s(m,0x4bb51a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bb51b
{
Step s(m,0x4bb51b,3);
return s.ret(4);
}
}
Transfer fn_4bb650(Machine& m,u32 pc){
switch(pc){
case 0x4bb650:goto L4bb650;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb650:
// guest 0x4bb650
{
Step s(m,0x4bb650,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb654
{
Step s(m,0x4bb654,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4e44u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bb65a
{
Step s(m,0x4bb65a,3);
return s.ret(4);
}
}
Transfer fn_4bb660(Machine& m,u32 pc){
switch(pc){
case 0x4bb660:goto L4bb660;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb660:
// guest 0x4bb660
{
Step s(m,0x4bb660,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x4bb664
{
Step s(m,0x4bb664,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4e48u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb66a
{
Step s(m,0x4bb66a,3);
return s.ret(4);
}
}
Transfer fn_4bb670(Machine& m,u32 pc){
switch(pc){
case 0x4bb670:goto L4bb670;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb670:
// guest 0x4bb670
{
Step s(m,0x4bb670,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4e49u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb677
{
Step s(m,0x4bb677,1);
return s.ret(0);
}
}
Transfer fn_4bb680(Machine& m,u32 pc){
switch(pc){
case 0x4bb680:goto L4bb680;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb680:
// guest 0x4bb680
{
Step s(m,0x4bb680,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4e49u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb687
{
Step s(m,0x4bb687,1);
return s.ret(0);
}
}
Transfer fn_4bb690(Machine& m,u32 pc){
switch(pc){
case 0x4bb690:goto L4bb690;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb690:
// guest 0x4bb690
{
Step s(m,0x4bb690,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb694
{
Step s(m,0x4bb694,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x516cu,32);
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
// guest 0x4bb69a
{
Step s(m,0x4bb69a,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x63u,32));
s.set_flag(516,((t0^0x63u^(t0-0x63u))>>4)&1);
s.set_flag(523,sborrow(t0,0x63u,32));
[[maybe_unused]] const Word t3=sub(t0,0x63u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4bb69d
{
Step s(m,0x4bb69d,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L4bb6b2;
}
// guest 0x4bb69f
{
Step s(m,0x4bb69f,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb6a3
{
Step s(m,0x4bb6a3,8);
[[maybe_unused]] const Word t0=add(0x4e4cu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x1u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x4bb6ab
{
Step s(m,0x4bb6ab,7);
[[maybe_unused]] const Word t0=add(0x4e50u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(8,4);
s.store(t2,4,t3);
s.retire();
}
L4bb6b2:
// guest 0x4bb6b2
{
Step s(m,0x4bb6b2,3);
return s.ret(8);
}
}
Transfer fn_4bb6c0(Machine& m,u32 pc){
switch(pc){
case 0x4bb6c0:goto L4bb6c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb6c0:
// guest 0x4bb6c0
{
Step s(m,0x4bb6c0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb6c4
{
Step s(m,0x4bb6c4,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x516cu,32);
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
// guest 0x4bb6ca
{
Step s(m,0x4bb6ca,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x63u,32));
s.set_flag(516,((t0^0x63u^(t0-0x63u))>>4)&1);
s.set_flag(523,sborrow(t0,0x63u,32));
[[maybe_unused]] const Word t3=sub(t0,0x63u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4bb6cd
{
Step s(m,0x4bb6cd,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L4bb6d7;
}
// guest 0x4bb6cf
{
Step s(m,0x4bb6cf,8);
[[maybe_unused]] const Word t0=add(0x4e4cu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x0u;
s.store(t2,1,t3);
s.retire();
}
L4bb6d7:
// guest 0x4bb6d7
{
Step s(m,0x4bb6d7,3);
return s.ret(4);
}
}
Transfer fn_4bb6e0(Machine& m,u32 pc){
switch(pc){
case 0x4bb6e0:goto L4bb6e0;
case 0x4bb6f1:goto L4bb6f1;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb6e0:
// guest 0x4bb6e0
{
Step s(m,0x4bb6e0,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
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
// guest 0x4bb6e5
{
Step s(m,0x4bb6e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb6f1;
}
// guest 0x4bb6e7
{
Step s(m,0x4bb6e7,5);
s.put(4,4,0xa577e0u);
s.retire();
}
// guest 0x4bb6ec
{
Step s(m,0x4bb6ec,5);
return s.call(0x4bb6e0,0x4afec0,0x4bb6f1);
}
L4bb6f1:
// guest 0x4bb6f1
{
Step s(m,0x4bb6f1,3);
return s.ret(4);
}
}
Transfer fn_4bb700(Machine& m,u32 pc){
switch(pc){
case 0x4bb700:goto L4bb700;
case 0x4bb757:goto L4bb757;
case 0x4bb774:goto L4bb774;
case 0x4bb7a5:goto L4bb7a5;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bb700:
// guest 0x4bb700
{
Step s(m,0x4bb700,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb701
{
Step s(m,0x4bb701,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bb703
{
Step s(m,0x4bb703,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5171u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.set_flag(512,carry(t1,0x1u,8));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,8));
[[maybe_unused]] const Word t4=add(t1,0x1u,8);
s.store(t0,1,t4);
[[maybe_unused]] const Word t6=s.load(t0,1);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x4bb70a
{
Step s(m,0x4bb70a,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5171u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x4bb710
{
Step s(m,0x4bb710,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bb713
{
Step s(m,0x4bb713,3);
s.put(8,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x4bb716
{
Step s(m,0x4bb716,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x516cu,32);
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
// guest 0x4bb71c
{
Step s(m,0x4bb71c,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5170u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb723
{
Step s(m,0x4bb723,2);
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
// guest 0x4bb725
{
Step s(m,0x4bb725,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bb7cb;
}
// guest 0x4bb72b
{
Step s(m,0x4bb72b,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4e48u,32);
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
// guest 0x4bb732
{
Step s(m,0x4bb732,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb779;
}
// guest 0x4bb734
{
Step s(m,0x4bb734,3);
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
// guest 0x4bb737
{
Step s(m,0x4bb737,6);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(0xc8u,32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x4bb73d
{
Step s(m,0x4bb73d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb73e
{
Step s(m,0x4bb73e,3);
s.set_flag(512,less(s.reg(4,1),0x1u,8));
s.set_flag(516,((s.reg(4,1)^0x1u^(s.reg(4,1)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),0x1u,8));
s.put(4,1,sub(s.reg(4,1),0x1u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4bb741
{
Step s(m,0x4bb741,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xecu,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4bb747
{
Step s(m,0x4bb747,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5171u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb74d
{
Step s(m,0x4bb74d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb74e
{
Step s(m,0x4bb74e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4bb751
{
Step s(m,0x4bb751,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb752
{
Step s(m,0x4bb752,5);
return s.call(0x4bb700,0x695030,0x4bb757);
}
L4bb757:
// guest 0x4bb757
{
Step s(m,0x4bb757,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb75a
{
Step s(m,0x4bb75a,6);
[[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
[[maybe_unused]] const Word t1=sext(0xc8u,32,64);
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
// guest 0x4bb760
{
Step s(m,0x4bb760,5);
[[maybe_unused]] const Word t0=0xc8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb765
{
Step s(m,0x4bb765,7);
[[maybe_unused]] const Word t0=add(0xffffff5cu,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x4bb76c
{
Step s(m,0x4bb76c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb76e
{
Step s(m,0x4bb76e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb76f
{
Step s(m,0x4bb76f,5);
return s.call(0x4bb700,0x695020,0x4bb774);
}
L4bb774:
// guest 0x4bb774
{
Step s(m,0x4bb774,3);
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
// guest 0x4bb777
{
Step s(m,0x4bb777,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb778
{
Step s(m,0x4bb778,1);
return s.ret(0);
}
L4bb779:
// guest 0x4bb779
{
Step s(m,0x4bb779,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4e4au,32);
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
// guest 0x4bb780
{
Step s(m,0x4bb780,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bb78b;
}
// guest 0x4bb782
{
Step s(m,0x4bb782,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5171u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bb789
{
Step s(m,0x4bb789,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb78a
{
Step s(m,0x4bb78a,1);
return s.ret(0);
}
L4bb78b:
// guest 0x4bb78b
{
Step s(m,0x4bb78b,6);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(0xc8u,32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x4bb791
{
Step s(m,0x4bb791,5);
[[maybe_unused]] const Word t0=0xc8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb796
{
Step s(m,0x4bb796,7);
[[maybe_unused]] const Word t0=add(0xffffff5cu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x4bb79d
{
Step s(m,0x4bb79d,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb79f
{
Step s(m,0x4bb79f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bb7a0
{
Step s(m,0x4bb7a0,5);
return s.call(0x4bb700,0x695020,0x4bb7a5);
}
L4bb7a5:
// guest 0x4bb7a5
{
Step s(m,0x4bb7a5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bb7a8
{
Step s(m,0x4bb7a8,6);
s.put(4,4,s.load(0x8b45f8u,4));
s.retire();
}
// guest 0x4bb7ae
{
Step s(m,0x4bb7ae,3);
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
// guest 0x4bb7b1
{
Step s(m,0x4bb7b1,6);
[[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
[[maybe_unused]] const Word t1=sext(0xc8u,32,64);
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
// guest 0x4bb7b7
{
Step s(m,0x4bb7b7,7);
[[maybe_unused]] const Word t0=add(0xffffff5cu,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x4bb7be
{
Step s(m,0x4bb7be,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4bb7c0
{
Step s(m,0x4bb7c0,7);
s.put(8,2,s.load(0x8b45fcu,2));
s.retire();
}
// guest 0x4bb7c7
{
Step s(m,0x4bb7c7,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
L4bb7cb:
// guest 0x4bb7cb
{
Step s(m,0x4bb7cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bb7cc
{
Step s(m,0x4bb7cc,1);
return s.ret(0);
}
}
Transfer fn_4bc040(Machine& m,u32 pc){
switch(pc){
case 0x4bc040:goto L4bc040;
case 0x4bc05b:goto L4bc05b;
case 0x4bc064:goto L4bc064;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc040:
// guest 0x4bc040
{
Step s(m,0x4bc040,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc041
{
Step s(m,0x4bc041,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc042
{
Step s(m,0x4bc042,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bc044
{
Step s(m,0x4bc044,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc047
{
Step s(m,0x4bc047,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4bc049
{
Step s(m,0x4bc049,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bc067;
}
// guest 0x4bc04b
{
Step s(m,0x4bc04b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc04f
{
Step s(m,0x4bc04f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bc052
{
Step s(m,0x4bc052,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc053
{
Step s(m,0x4bc053,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc054
{
Step s(m,0x4bc054,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc055
{
Step s(m,0x4bc055,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc056
{
Step s(m,0x4bc056,5);
return s.call(0x4bc040,0x409c80,0x4bc05b);
}
L4bc05b:
// guest 0x4bc05b
{
Step s(m,0x4bc05b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc05e
{
Step s(m,0x4bc05e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc05f
{
Step s(m,0x4bc05f,5);
return s.call(0x4bc040,0x694fc6,0x4bc064);
}
L4bc064:
// guest 0x4bc064
{
Step s(m,0x4bc064,3);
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
L4bc067:
// guest 0x4bc067
{
Step s(m,0x4bc067,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bc06e
{
Step s(m,0x4bc06e,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bc075
{
Step s(m,0x4bc075,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bc07c
{
Step s(m,0x4bc07c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bc07d
{
Step s(m,0x4bc07d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc07e
{
Step s(m,0x4bc07e,1);
return s.ret(0);
}
}
Transfer fn_4bc3f0(Machine& m,u32 pc){
switch(pc){
case 0x4bc3f0:goto L4bc3f0;
case 0x4bc3f8:goto L4bc3f8;
case 0x4bc405:goto L4bc405;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc3f0:
// guest 0x4bc3f0
{
Step s(m,0x4bc3f0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc3f1
{
Step s(m,0x4bc3f1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bc3f3
{
Step s(m,0x4bc3f3,5);
return s.call(0x4bc3f0,0x4bc340,0x4bc3f8);
}
L4bc3f8:
// guest 0x4bc3f8
{
Step s(m,0x4bc3f8,5);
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
// guest 0x4bc3fd
{
Step s(m,0x4bc3fd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bc408;
}
// guest 0x4bc3ff
{
Step s(m,0x4bc3ff,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc400
{
Step s(m,0x4bc400,5);
return s.call(0x4bc3f0,0x694fc6,0x4bc405);
}
L4bc405:
// guest 0x4bc405
{
Step s(m,0x4bc405,3);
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
L4bc408:
// guest 0x4bc408
{
Step s(m,0x4bc408,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bc40a
{
Step s(m,0x4bc40a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bc40b
{
Step s(m,0x4bc40b,3);
return s.ret(4);
}
}
Transfer fn_4bc410(Machine& m,u32 pc){
switch(pc){
case 0x4bc410:goto L4bc410;
case 0x4bc458:goto L4bc458;
case 0x4bc479:goto L4bc479;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc410:
// guest 0x4bc410
{
Step s(m,0x4bc410,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc411
{
Step s(m,0x4bc411,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc412
{
Step s(m,0x4bc412,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bc414
{
Step s(m,0x4bc414,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bc417
{
Step s(m,0x4bc417,2);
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
// guest 0x4bc419
{
Step s(m,0x4bc419,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bc41f;
}
// guest 0x4bc41b
{
Step s(m,0x4bc41b,2);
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
// guest 0x4bc41d
{
Step s(m,0x4bc41d,2);
s.retire();
goto L4bc427;
}
L4bc41f:
// guest 0x4bc41f
{
Step s(m,0x4bc41f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc422
{
Step s(m,0x4bc422,2);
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
// guest 0x4bc424
{
Step s(m,0x4bc424,3);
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
L4bc427:
// guest 0x4bc427
{
Step s(m,0x4bc427,2);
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
// guest 0x4bc429
{
Step s(m,0x4bc429,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bc467;
}
// guest 0x4bc42b
{
Step s(m,0x4bc42b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc42e
{
Step s(m,0x4bc42e,2);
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
// guest 0x4bc430
{
Step s(m,0x4bc430,3);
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
// guest 0x4bc433
{
Step s(m,0x4bc433,2);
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
// guest 0x4bc435
{
Step s(m,0x4bc435,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bc467;
}
// guest 0x4bc437
{
Step s(m,0x4bc437,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc43b
{
Step s(m,0x4bc43b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4bc43f
{
Step s(m,0x4bc43f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc440
{
Step s(m,0x4bc440,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4bc443
{
Step s(m,0x4bc443,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4bc448
{
Step s(m,0x4bc448,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc44c
{
Step s(m,0x4bc44c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc44d
{
Step s(m,0x4bc44d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc44e
{
Step s(m,0x4bc44e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc44f
{
Step s(m,0x4bc44f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc450
{
Step s(m,0x4bc450,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc452
{
Step s(m,0x4bc452,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc453
{
Step s(m,0x4bc453,5);
return s.call(0x4bc410,0x4c5ca0,0x4bc458);
}
L4bc458:
// guest 0x4bc458
{
Step s(m,0x4bc458,3);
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
// guest 0x4bc45b
{
Step s(m,0x4bc45b,3);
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
// guest 0x4bc45e
{
Step s(m,0x4bc45e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bc461
{
Step s(m,0x4bc461,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4bc462
{
Step s(m,0x4bc462,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bc463
{
Step s(m,0x4bc463,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc464
{
Step s(m,0x4bc464,3);
return s.ret(4);
}
L4bc467:
// guest 0x4bc467
{
Step s(m,0x4bc467,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc46b
{
Step s(m,0x4bc46b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc46e
{
Step s(m,0x4bc46e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc46f
{
Step s(m,0x4bc46f,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc471
{
Step s(m,0x4bc471,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc472
{
Step s(m,0x4bc472,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bc474
{
Step s(m,0x4bc474,5);
return s.call(0x4bc410,0x4bc080,0x4bc479);
}
L4bc479:
// guest 0x4bc479
{
Step s(m,0x4bc479,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bc47a
{
Step s(m,0x4bc47a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4bc47b
{
Step s(m,0x4bc47b,3);
return s.ret(4);
}
}
Transfer fn_4bc640(Machine& m,u32 pc){
switch(pc){
case 0x4bc640:goto L4bc640;
case 0x4bc64b:goto L4bc64b;
case 0x4bc655:goto L4bc655;
case 0x4bc65c:goto L4bc65c;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc640:
// guest 0x4bc640
{
Step s(m,0x4bc640,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc641
{
Step s(m,0x4bc641,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4bc645
{
Step s(m,0x4bc645,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc646
{
Step s(m,0x4bc646,5);
return s.call(0x4bc640,0x4bb6e0,0x4bc64b);
}
L4bc64b:
// guest 0x4bc64b
{
Step s(m,0x4bc64b,2);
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
// guest 0x4bc64d
{
Step s(m,0x4bc64d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4bc64e
{
Step s(m,0x4bc64e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bc65c;
}
// guest 0x4bc650
{
Step s(m,0x4bc650,5);
return s.call(0x4bc640,0x4b9120,0x4bc655);
}
L4bc655:
// guest 0x4bc655
{
Step s(m,0x4bc655,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x4bc657
{
Step s(m,0x4bc657,5);
return s.call(0x4bc640,0x4b90e0,0x4bc65c);
}
L4bc65c:
// guest 0x4bc65c
{
Step s(m,0x4bc65c,3);
return s.ret(4);
}
}
Transfer fn_4bc830(Machine& m,u32 pc){
switch(pc){
case 0x4bc830:goto L4bc830;
case 0x4bc838:goto L4bc838;
case 0x4bc83f:goto L4bc83f;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc830:
// guest 0x4bc830
{
Step s(m,0x4bc830,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bc831
{
Step s(m,0x4bc831,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bc833
{
Step s(m,0x4bc833,5);
return s.call(0x4bc830,0x4bbfd0,0x4bc838);
}
L4bc838:
// guest 0x4bc838
{
Step s(m,0x4bc838,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bc83a
{
Step s(m,0x4bc83a,5);
return s.call(0x4bc830,0x4e8a90,0x4bc83f);
}
L4bc83f:
// guest 0x4bc83f
{
Step s(m,0x4bc83f,3);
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
// guest 0x4bc842
{
Step s(m,0x4bc842,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5200u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bc848
{
Step s(m,0x4bc848,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bc849
{
Step s(m,0x4bc849,1);
return s.ret(0);
}
}
Transfer fn_4bc8e0(Machine& m,u32 pc){
switch(pc){
case 0x4bc8e0:goto L4bc8e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bc8e0:
// guest 0x4bc8e0
{
Step s(m,0x4bc8e0,6);
[[maybe_unused]] const Word t0=0x8b4698u;
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x4bc8e6
{
Step s(m,0x4bc8e6,5);
s.put(0,4,s.load(0xa58accu,4));
s.retire();
}
// guest 0x4bc8eb
{
Step s(m,0x4bc8eb,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4bc8ed
{
Step s(m,0x4bc8ed,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bc8fa;
}
// guest 0x4bc8ef
{
Step s(m,0x4bc8ef,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bc8f2
{
Step s(m,0x4bc8f2,3);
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
// guest 0x4bc8f5
{
Step s(m,0x4bc8f5,5);
s.store(0xa58accu,4,s.reg(0,4));
s.retire();
}
L4bc8fa:
// guest 0x4bc8fa
{
Step s(m,0x4bc8fa,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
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
// guest 0x4bc8fd
{
Step s(m,0x4bc8fd,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L4bc909;
}
// guest 0x4bc8ff
{
Step s(m,0x4bc8ff,10);
s.store(0xa58accu,4,0x0u);
s.retire();
}
L4bc909:
// guest 0x4bc909
{
Step s(m,0x4bc909,1);
return s.ret(0);
}
}
Transfer fn_4bd200(Machine& m,u32 pc){
switch(pc){
case 0x4bd200:goto L4bd200;
case 0x4bd208:goto L4bd208;
case 0x4bd215:goto L4bd215;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bd200:
// guest 0x4bd200
{
Step s(m,0x4bd200,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bd201
{
Step s(m,0x4bd201,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bd203
{
Step s(m,0x4bd203,5);
return s.call(0x4bd200,0x4219b0,0x4bd208);
}
L4bd208:
// guest 0x4bd208
{
Step s(m,0x4bd208,5);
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
// guest 0x4bd20d
{
Step s(m,0x4bd20d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bd218;
}
// guest 0x4bd20f
{
Step s(m,0x4bd20f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bd210
{
Step s(m,0x4bd210,5);
return s.call(0x4bd200,0x694fc6,0x4bd215);
}
L4bd215:
// guest 0x4bd215
{
Step s(m,0x4bd215,3);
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
L4bd218:
// guest 0x4bd218
{
Step s(m,0x4bd218,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bd21a
{
Step s(m,0x4bd21a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bd21b
{
Step s(m,0x4bd21b,3);
return s.ret(4);
}
}
Transfer fn_4bd680(Machine& m,u32 pc){
switch(pc){
case 0x4bd680:goto L4bd680;
case 0x4bd688:goto L4bd688;
case 0x4bd695:goto L4bd695;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bd680:
// guest 0x4bd680
{
Step s(m,0x4bd680,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bd681
{
Step s(m,0x4bd681,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bd683
{
Step s(m,0x4bd683,5);
return s.call(0x4bd680,0x4bd600,0x4bd688);
}
L4bd688:
// guest 0x4bd688
{
Step s(m,0x4bd688,5);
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
// guest 0x4bd68d
{
Step s(m,0x4bd68d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bd698;
}
// guest 0x4bd68f
{
Step s(m,0x4bd68f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bd690
{
Step s(m,0x4bd690,5);
return s.call(0x4bd680,0x694fc6,0x4bd695);
}
L4bd695:
// guest 0x4bd695
{
Step s(m,0x4bd695,3);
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
L4bd698:
// guest 0x4bd698
{
Step s(m,0x4bd698,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bd69a
{
Step s(m,0x4bd69a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bd69b
{
Step s(m,0x4bd69b,3);
return s.ret(4);
}
}
Transfer fn_4be860(Machine& m,u32 pc){
switch(pc){
case 0x4be860:goto L4be860;
case 0x4be88b:goto L4be88b;
case 0x4be892:goto L4be892;
default: throw Fault{Stop::unknown_pc,pc};
}
L4be860:
// guest 0x4be860
{
Step s(m,0x4be860,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4be861
{
Step s(m,0x4be861,2);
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
// guest 0x4be863
{
Step s(m,0x4be863,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4be864
{
Step s(m,0x4be864,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4be868
{
Step s(m,0x4be868,2);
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
// guest 0x4be86a
{
Step s(m,0x4be86a,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4be86c
{
Step s(m,0x4be86c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be86f
{
Step s(m,0x4be86f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be872
{
Step s(m,0x4be872,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be875
{
Step s(m,0x4be875,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4be87e;
}
// guest 0x4be877
{
Step s(m,0x4be877,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4be878
{
Step s(m,0x4be878,2);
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
// guest 0x4be87a
{
Step s(m,0x4be87a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4be87b
{
Step s(m,0x4be87b,3);
return s.ret(4);
}
L4be87e:
// guest 0x4be87e
{
Step s(m,0x4be87e,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x3fffffffu,32));
s.set_flag(516,((t0^0x3fffffffu^(t0-0x3fffffffu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3fffffffu,32));
[[maybe_unused]] const Word t3=sub(t0,0x3fffffffu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4be884
{
Step s(m,0x4be884,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4be88b;
}
// guest 0x4be886
{
Step s(m,0x4be886,5);
return s.call(0x4be860,0x40da20,0x4be88b);
}
L4be88b:
// guest 0x4be88b
{
Step s(m,0x4be88b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4be88c
{
Step s(m,0x4be88c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4be88d
{
Step s(m,0x4be88d,5);
return s.call(0x4be860,0x7b2480,0x4be892);
}
L4be892:
// guest 0x4be892
{
Step s(m,0x4be892,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be895
{
Step s(m,0x4be895,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be898
{
Step s(m,0x4be898,3);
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
// guest 0x4be89b
{
Step s(m,0x4be89b,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4be89e
{
Step s(m,0x4be89e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4be8a1
{
Step s(m,0x4be8a1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4be8a2
{
Step s(m,0x4be8a2,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x4be8a4
{
Step s(m,0x4be8a4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4be8a5
{
Step s(m,0x4be8a5,3);
return s.ret(4);
}
}
Transfer fn_4bea70(Machine& m,u32 pc){
switch(pc){
case 0x4bea70:goto L4bea70;
case 0x4bea78:goto L4bea78;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bea70:
// guest 0x4bea70
{
Step s(m,0x4bea70,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bea71
{
Step s(m,0x4bea71,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bea73
{
Step s(m,0x4bea73,5);
return s.call(0x4bea70,0x4bc480,0x4bea78);
}
L4bea78:
// guest 0x4bea78
{
Step s(m,0x4bea78,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5174u,32);
[[maybe_unused]] const Word t1=0x8a8688u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bea82
{
Step s(m,0x4bea82,2);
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
// guest 0x4bea84
{
Step s(m,0x4bea84,6);
[[maybe_unused]] const Word t0=0x8b4844u;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x4bea8a
{
Step s(m,0x4bea8a,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5174u,32);
[[maybe_unused]] const Word t1=0x8b4838u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bea94
{
Step s(m,0x4bea94,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5178u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bea9a
{
Step s(m,0x4bea9a,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x517cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4beaa0
{
Step s(m,0x4beaa0,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4beaa2
{
Step s(m,0x4beaa2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4beaa3
{
Step s(m,0x4beaa3,1);
return s.ret(0);
}
}
Transfer fn_4bebd0(Machine& m,u32 pc){
switch(pc){
case 0x4bebd0:goto L4bebd0;
case 0x4bebe3:goto L4bebe3;
case 0x4bec0b:goto L4bec0b;
case 0x4bec18:goto L4bec18;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bebd0:
// guest 0x4bebd0
{
Step s(m,0x4bebd0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bebd1
{
Step s(m,0x4bebd1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bebd3
{
Step s(m,0x4bebd3,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x517cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4bebd9
{
Step s(m,0x4bebd9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4bebdb
{
Step s(m,0x4bebdb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bebe6;
}
// guest 0x4bebdd
{
Step s(m,0x4bebdd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bebde
{
Step s(m,0x4bebde,5);
return s.call(0x4bebd0,0x694fc6,0x4bebe3);
}
L4bebe3:
// guest 0x4bebe3
{
Step s(m,0x4bebe3,3);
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
L4bebe6:
// guest 0x4bebe6
{
Step s(m,0x4bebe6,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4bebe8
{
Step s(m,0x4bebe8,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x517cu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bebf2
{
Step s(m,0x4bebf2,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5180u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bebfc
{
Step s(m,0x4bebfc,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5184u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4bec06
{
Step s(m,0x4bec06,5);
return s.call(0x4bebd0,0x4bc340,0x4bec0b);
}
L4bec0b:
// guest 0x4bec0b
{
Step s(m,0x4bec0b,5);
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
// guest 0x4bec10
{
Step s(m,0x4bec10,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4bec1b;
}
// guest 0x4bec12
{
Step s(m,0x4bec12,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bec13
{
Step s(m,0x4bec13,5);
return s.call(0x4bebd0,0x694fc6,0x4bec18);
}
L4bec18:
// guest 0x4bec18
{
Step s(m,0x4bec18,3);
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
L4bec1b:
// guest 0x4bec1b
{
Step s(m,0x4bec1b,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4bec1d
{
Step s(m,0x4bec1d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4bec1e
{
Step s(m,0x4bec1e,3);
return s.ret(4);
}
}
Transfer fn_4bec90(Machine& m,u32 pc){
switch(pc){
case 0x4bec90:goto L4bec90;
case 0x4bec98:goto L4bec98;
case 0x4beca5:goto L4beca5;
default: throw Fault{Stop::unknown_pc,pc};
}
L4bec90:
// guest 0x4bec90
{
Step s(m,0x4bec90,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4bec91
{
Step s(m,0x4bec91,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4bec93
{
Step s(m,0x4bec93,5);
return s.call(0x4bec90,0x4beab0,0x4bec98);
}
L4bec98:
// guest 0x4bec98
{
Step s(m,0x4bec98,5);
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
// guest 0x4bec9d
{
Step s(m,0x4bec9d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4beca8;
}
// guest 0x4bec9f
{
Step s(m,0x4bec9f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4beca0
{
Step s(m,0x4beca0,5);
return s.call(0x4bec90,0x694fc6,0x4beca5);
}
L4beca5:
// guest 0x4beca5
{
Step s(m,0x4beca5,3);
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
L4beca8:
// guest 0x4beca8
{
Step s(m,0x4beca8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4becaa
{
Step s(m,0x4becaa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4becab
{
Step s(m,0x4becab,3);
return s.ret(4);
}
}
}
