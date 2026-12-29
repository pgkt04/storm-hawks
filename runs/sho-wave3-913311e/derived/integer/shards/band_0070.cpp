#include "machine.hpp"
namespace pcode::integer {
Transfer fn_701800(Machine& m,u32 pc){
switch(pc){
case 0x701800:goto L701800;
case 0x701818:goto L701818;
default: throw Fault{Stop::unknown_pc,pc};
}
L701800:
// guest 0x701800
{
Step s(m,0x701800,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x701803
{
Step s(m,0x701803,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x701806
{
Step s(m,0x701806,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70180a
{
Step s(m,0x70180a,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x701810
{
Step s(m,0x701810,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701811
{
Step s(m,0x701811,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701812
{
Step s(m,0x701812,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701813
{
Step s(m,0x701813,5);
return s.call(0x701800,0x6e15d0,0x701818);
}
L701818:
// guest 0x701818
{
Step s(m,0x701818,3);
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
// guest 0x70181b
{
Step s(m,0x70181b,2);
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
// guest 0x70181d
{
Step s(m,0x70181d,1);
return s.ret(0);
}
}
Transfer fn_701820(Machine& m,u32 pc){
switch(pc){
case 0x701820:goto L701820;
case 0x701838:goto L701838;
case 0x701842:goto L701842;
case 0x70185a:goto L70185a;
case 0x70186f:goto L70186f;
default: throw Fault{Stop::unknown_pc,pc};
}
L701820:
// guest 0x701820
{
Step s(m,0x701820,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x701824
{
Step s(m,0x701824,2);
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
// guest 0x701826
{
Step s(m,0x701826,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L701855;
}
// guest 0x701828
{
Step s(m,0x701828,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70182c
{
Step s(m,0x70182c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70182e
{
Step s(m,0x70182e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L701855;
}
// guest 0x701830
{
Step s(m,0x701830,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701831
{
Step s(m,0x701831,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701832
{
Step s(m,0x701832,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701833
{
Step s(m,0x701833,5);
return s.call(0x701820,0x6df3d0,0x701838);
}
L701838:
// guest 0x701838
{
Step s(m,0x701838,3);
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
// guest 0x70183b
{
Step s(m,0x70183b,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x70183d
{
Step s(m,0x70183d,5);
return s.call(0x701820,0x6e0fc0,0x701842);
}
L701842:
// guest 0x701842
{
Step s(m,0x701842,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x701844
{
Step s(m,0x701844,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70184b;
}
// guest 0x701846
{
Step s(m,0x701846,3);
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
// guest 0x701849
{
Step s(m,0x701849,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70184a
{
Step s(m,0x70184a,1);
return s.ret(0);
}
L70184b:
// guest 0x70184b
{
Step s(m,0x70184b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70184f
{
Step s(m,0x70184f,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x701851
{
Step s(m,0x701851,2);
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
// guest 0x701853
{
Step s(m,0x701853,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x701854
{
Step s(m,0x701854,1);
return s.ret(0);
}
L701855:
// guest 0x701855
{
Step s(m,0x701855,5);
return s.call(0x701820,0x6e0fc0,0x70185a);
}
L70185a:
// guest 0x70185a
{
Step s(m,0x70185a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70185c
{
Step s(m,0x70185c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L701872;
}
// guest 0x70185e
{
Step s(m,0x70185e,6);
s.put(4,4,s.load(0xa18720u,4));
s.retire();
}
// guest 0x701864
{
Step s(m,0x701864,5);
[[maybe_unused]] const Word t0=0x8d6c90u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x701869
{
Step s(m,0x701869,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70186a
{
Step s(m,0x70186a,5);
return s.call(0x701820,0x6e0f80,0x70186f);
}
L70186f:
// guest 0x70186f
{
Step s(m,0x70186f,3);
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
L701872:
// guest 0x701872
{
Step s(m,0x701872,3);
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
// guest 0x701875
{
Step s(m,0x701875,1);
return s.ret(0);
}
}
Transfer fn_701b20(Machine& m,u32 pc){
switch(pc){
case 0x701b20:goto L701b20;
default: throw Fault{Stop::unknown_pc,pc};
}
L701b20:
// guest 0x701b20
{
Step s(m,0x701b20,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x701b24
{
Step s(m,0x701b24,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x701b26
{
Step s(m,0x701b26,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L701b44;
}
// guest 0x701b28
{
Step s(m,0x701b28,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x701b2b
{
Step s(m,0x701b2b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x701b2e
{
Step s(m,0x701b2e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x701b30
{
Step s(m,0x701b30,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L701b44;
}
// guest 0x701b32
{
Step s(m,0x701b32,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x48u,32);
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
// guest 0x701b36
{
Step s(m,0x701b36,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L701b3e;
}
// guest 0x701b38
{
Step s(m,0x701b38,4);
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
// guest 0x701b3c
{
Step s(m,0x701b3c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L701b44;
}
L701b3e:
// guest 0x701b3e
{
Step s(m,0x701b3e,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x701b43
{
Step s(m,0x701b43,1);
return s.ret(0);
}
L701b44:
// guest 0x701b44
{
Step s(m,0x701b44,2);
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
// guest 0x701b46
{
Step s(m,0x701b46,1);
return s.ret(0);
}
}
Transfer fn_702570(Machine& m,u32 pc){
switch(pc){
case 0x702570:goto L702570;
case 0x702586:goto L702586;
default: throw Fault{Stop::unknown_pc,pc};
}
L702570:
// guest 0x702570
{
Step s(m,0x702570,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x702574
{
Step s(m,0x702574,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x702578
{
Step s(m,0x702578,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70257c
{
Step s(m,0x70257c,2);
[[maybe_unused]] const Word t0=0x18u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70257e
{
Step s(m,0x70257e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70257f
{
Step s(m,0x70257f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702580
{
Step s(m,0x702580,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702581
{
Step s(m,0x702581,5);
return s.call(0x702570,0x701d30,0x702586);
}
L702586:
// guest 0x702586
{
Step s(m,0x702586,3);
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
// guest 0x702589
{
Step s(m,0x702589,1);
return s.ret(0);
}
}
Transfer fn_702670(Machine& m,u32 pc){
switch(pc){
case 0x702670:goto L702670;
case 0x70268b:goto L70268b;
default: throw Fault{Stop::unknown_pc,pc};
}
L702670:
// guest 0x702670
{
Step s(m,0x702670,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702671
{
Step s(m,0x702671,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x702675
{
Step s(m,0x702675,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702676
{
Step s(m,0x702676,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70267a
{
Step s(m,0x70267a,5);
[[maybe_unused]] const Word t0=0x8d6e3cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70267f
{
Step s(m,0x70267f,2);
[[maybe_unused]] const Word t0=0x40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702681
{
Step s(m,0x702681,5);
[[maybe_unused]] const Word t0=0x84u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702686
{
Step s(m,0x702686,5);
return s.call(0x702670,0x7025e0,0x70268b);
}
L70268b:
// guest 0x70268b
{
Step s(m,0x70268b,3);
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
// guest 0x70268e
{
Step s(m,0x70268e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70268f
{
Step s(m,0x70268f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x702690
{
Step s(m,0x702690,1);
return s.ret(0);
}
}
Transfer fn_7026a0(Machine& m,u32 pc){
switch(pc){
case 0x7026a0:goto L7026a0;
case 0x7026bb:goto L7026bb;
default: throw Fault{Stop::unknown_pc,pc};
}
L7026a0:
// guest 0x7026a0
{
Step s(m,0x7026a0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026a1
{
Step s(m,0x7026a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7026a5
{
Step s(m,0x7026a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026a6
{
Step s(m,0x7026a6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7026aa
{
Step s(m,0x7026aa,5);
[[maybe_unused]] const Word t0=0x8d6e40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026af
{
Step s(m,0x7026af,2);
[[maybe_unused]] const Word t0=0x3cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026b1
{
Step s(m,0x7026b1,5);
[[maybe_unused]] const Word t0=0x80u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026b6
{
Step s(m,0x7026b6,5);
return s.call(0x7026a0,0x7025e0,0x7026bb);
}
L7026bb:
// guest 0x7026bb
{
Step s(m,0x7026bb,3);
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
// guest 0x7026be
{
Step s(m,0x7026be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7026bf
{
Step s(m,0x7026bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7026c0
{
Step s(m,0x7026c0,1);
return s.ret(0);
}
}
Transfer fn_7026d0(Machine& m,u32 pc){
switch(pc){
case 0x7026d0:goto L7026d0;
case 0x7026e8:goto L7026e8;
default: throw Fault{Stop::unknown_pc,pc};
}
L7026d0:
// guest 0x7026d0
{
Step s(m,0x7026d0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026d1
{
Step s(m,0x7026d1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7026d5
{
Step s(m,0x7026d5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026d6
{
Step s(m,0x7026d6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7026da
{
Step s(m,0x7026da,5);
[[maybe_unused]] const Word t0=0x8d6e44u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026df
{
Step s(m,0x7026df,2);
[[maybe_unused]] const Word t0=0x38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026e1
{
Step s(m,0x7026e1,2);
[[maybe_unused]] const Word t0=0x7cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026e3
{
Step s(m,0x7026e3,5);
return s.call(0x7026d0,0x7025e0,0x7026e8);
}
L7026e8:
// guest 0x7026e8
{
Step s(m,0x7026e8,3);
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
// guest 0x7026eb
{
Step s(m,0x7026eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7026ec
{
Step s(m,0x7026ec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7026ed
{
Step s(m,0x7026ed,1);
return s.ret(0);
}
}
Transfer fn_7026f0(Machine& m,u32 pc){
switch(pc){
case 0x7026f0:goto L7026f0;
case 0x702708:goto L702708;
default: throw Fault{Stop::unknown_pc,pc};
}
L7026f0:
// guest 0x7026f0
{
Step s(m,0x7026f0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026f1
{
Step s(m,0x7026f1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7026f5
{
Step s(m,0x7026f5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026f6
{
Step s(m,0x7026f6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7026fa
{
Step s(m,0x7026fa,5);
[[maybe_unused]] const Word t0=0x8d6e48u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7026ff
{
Step s(m,0x7026ff,2);
[[maybe_unused]] const Word t0=0x30u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702701
{
Step s(m,0x702701,2);
[[maybe_unused]] const Word t0=0x74u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702703
{
Step s(m,0x702703,5);
return s.call(0x7026f0,0x7025e0,0x702708);
}
L702708:
// guest 0x702708
{
Step s(m,0x702708,3);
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
// guest 0x70270b
{
Step s(m,0x70270b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70270c
{
Step s(m,0x70270c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70270d
{
Step s(m,0x70270d,1);
return s.ret(0);
}
}
Transfer fn_702710(Machine& m,u32 pc){
switch(pc){
case 0x702710:goto L702710;
case 0x702728:goto L702728;
default: throw Fault{Stop::unknown_pc,pc};
}
L702710:
// guest 0x702710
{
Step s(m,0x702710,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702711
{
Step s(m,0x702711,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x702715
{
Step s(m,0x702715,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702716
{
Step s(m,0x702716,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70271a
{
Step s(m,0x70271a,5);
[[maybe_unused]] const Word t0=0x8d6e4cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70271f
{
Step s(m,0x70271f,2);
[[maybe_unused]] const Word t0=0x34u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702721
{
Step s(m,0x702721,2);
[[maybe_unused]] const Word t0=0x78u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702723
{
Step s(m,0x702723,5);
return s.call(0x702710,0x7025e0,0x702728);
}
L702728:
// guest 0x702728
{
Step s(m,0x702728,3);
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
// guest 0x70272b
{
Step s(m,0x70272b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70272c
{
Step s(m,0x70272c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70272d
{
Step s(m,0x70272d,1);
return s.ret(0);
}
}
Transfer fn_702730(Machine& m,u32 pc){
switch(pc){
case 0x702730:goto L702730;
case 0x702748:goto L702748;
default: throw Fault{Stop::unknown_pc,pc};
}
L702730:
// guest 0x702730
{
Step s(m,0x702730,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702731
{
Step s(m,0x702731,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x702735
{
Step s(m,0x702735,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702736
{
Step s(m,0x702736,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70273a
{
Step s(m,0x70273a,5);
[[maybe_unused]] const Word t0=0x8d6e50u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70273f
{
Step s(m,0x70273f,2);
[[maybe_unused]] const Word t0=0x4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702741
{
Step s(m,0x702741,2);
[[maybe_unused]] const Word t0=0x60u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702743
{
Step s(m,0x702743,5);
return s.call(0x702730,0x7025e0,0x702748);
}
L702748:
// guest 0x702748
{
Step s(m,0x702748,3);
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
// guest 0x70274b
{
Step s(m,0x70274b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70274c
{
Step s(m,0x70274c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70274d
{
Step s(m,0x70274d,1);
return s.ret(0);
}
}
Transfer fn_702750(Machine& m,u32 pc){
switch(pc){
case 0x702750:goto L702750;
case 0x702768:goto L702768;
default: throw Fault{Stop::unknown_pc,pc};
}
L702750:
// guest 0x702750
{
Step s(m,0x702750,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702751
{
Step s(m,0x702751,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x702755
{
Step s(m,0x702755,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702756
{
Step s(m,0x702756,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70275a
{
Step s(m,0x70275a,5);
[[maybe_unused]] const Word t0=0x8d6e54u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70275f
{
Step s(m,0x70275f,2);
[[maybe_unused]] const Word t0=0xcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702761
{
Step s(m,0x702761,2);
[[maybe_unused]] const Word t0=0x68u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702763
{
Step s(m,0x702763,5);
return s.call(0x702750,0x7025e0,0x702768);
}
L702768:
// guest 0x702768
{
Step s(m,0x702768,3);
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
// guest 0x70276b
{
Step s(m,0x70276b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70276c
{
Step s(m,0x70276c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70276d
{
Step s(m,0x70276d,1);
return s.ret(0);
}
}
Transfer fn_702770(Machine& m,u32 pc){
switch(pc){
case 0x702770:goto L702770;
case 0x70278e:goto L70278e;
default: throw Fault{Stop::unknown_pc,pc};
}
L702770:
// guest 0x702770
{
Step s(m,0x702770,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702771
{
Step s(m,0x702771,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x702775
{
Step s(m,0x702775,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702776
{
Step s(m,0x702776,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70277a
{
Step s(m,0x70277a,5);
[[maybe_unused]] const Word t0=0x8d6e58u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70277f
{
Step s(m,0x70277f,5);
[[maybe_unused]] const Word t0=0x88u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702784
{
Step s(m,0x702784,5);
[[maybe_unused]] const Word t0=0x90u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x702789
{
Step s(m,0x702789,5);
return s.call(0x702770,0x7025e0,0x70278e);
}
L70278e:
// guest 0x70278e
{
Step s(m,0x70278e,3);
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
// guest 0x702791
{
Step s(m,0x702791,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x702792
{
Step s(m,0x702792,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x702793
{
Step s(m,0x702793,1);
return s.ret(0);
}
}
Transfer fn_7027a0(Machine& m,u32 pc){
switch(pc){
case 0x7027a0:goto L7027a0;
case 0x7027be:goto L7027be;
default: throw Fault{Stop::unknown_pc,pc};
}
L7027a0:
// guest 0x7027a0
{
Step s(m,0x7027a0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7027a1
{
Step s(m,0x7027a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7027a5
{
Step s(m,0x7027a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7027a6
{
Step s(m,0x7027a6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7027aa
{
Step s(m,0x7027aa,5);
[[maybe_unused]] const Word t0=0x8d6e54u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7027af
{
Step s(m,0x7027af,5);
[[maybe_unused]] const Word t0=0x8cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7027b4
{
Step s(m,0x7027b4,5);
[[maybe_unused]] const Word t0=0x94u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7027b9
{
Step s(m,0x7027b9,5);
return s.call(0x7027a0,0x7025e0,0x7027be);
}
L7027be:
// guest 0x7027be
{
Step s(m,0x7027be,3);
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
// guest 0x7027c1
{
Step s(m,0x7027c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7027c2
{
Step s(m,0x7027c2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7027c3
{
Step s(m,0x7027c3,1);
return s.ret(0);
}
}
Transfer fn_7028a0(Machine& m,u32 pc){
switch(pc){
case 0x7028a0:goto L7028a0;
case 0x7028b8:goto L7028b8;
default: throw Fault{Stop::unknown_pc,pc};
}
L7028a0:
// guest 0x7028a0
{
Step s(m,0x7028a0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028a1
{
Step s(m,0x7028a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7028a5
{
Step s(m,0x7028a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028a6
{
Step s(m,0x7028a6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7028aa
{
Step s(m,0x7028aa,5);
[[maybe_unused]] const Word t0=0x8d6e60u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028af
{
Step s(m,0x7028af,2);
[[maybe_unused]] const Word t0=0x10u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028b1
{
Step s(m,0x7028b1,2);
[[maybe_unused]] const Word t0=0x6cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028b3
{
Step s(m,0x7028b3,5);
return s.call(0x7028a0,0x7025e0,0x7028b8);
}
L7028b8:
// guest 0x7028b8
{
Step s(m,0x7028b8,3);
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
// guest 0x7028bb
{
Step s(m,0x7028bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7028bc
{
Step s(m,0x7028bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7028bd
{
Step s(m,0x7028bd,1);
return s.ret(0);
}
}
Transfer fn_7028c0(Machine& m,u32 pc){
switch(pc){
case 0x7028c0:goto L7028c0;
case 0x7028ec:goto L7028ec;
case 0x702902:goto L702902;
default: throw Fault{Stop::unknown_pc,pc};
}
L7028c0:
// guest 0x7028c0
{
Step s(m,0x7028c0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7028c4
{
Step s(m,0x7028c4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7028c7
{
Step s(m,0x7028c7,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x8u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7028cb
{
Step s(m,0x7028cb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7028f0;
}
// guest 0x7028cd
{
Step s(m,0x7028cd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7028d0
{
Step s(m,0x7028d0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7028d2
{
Step s(m,0x7028d2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7028f0;
}
// guest 0x7028d4
{
Step s(m,0x7028d4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x70u,32);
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
// guest 0x7028d8
{
Step s(m,0x7028d8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7028f0;
}
// guest 0x7028da
{
Step s(m,0x7028da,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7028de
{
Step s(m,0x7028de,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7028e2
{
Step s(m,0x7028e2,2);
[[maybe_unused]] const Word t0=0x70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028e4
{
Step s(m,0x7028e4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028e5
{
Step s(m,0x7028e5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028e6
{
Step s(m,0x7028e6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028e7
{
Step s(m,0x7028e7,5);
return s.call(0x7028c0,0x701d30,0x7028ec);
}
L7028ec:
// guest 0x7028ec
{
Step s(m,0x7028ec,3);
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
// guest 0x7028ef
{
Step s(m,0x7028ef,1);
return s.ret(0);
}
L7028f0:
// guest 0x7028f0
{
Step s(m,0x7028f0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7028f4
{
Step s(m,0x7028f4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7028f8
{
Step s(m,0x7028f8,2);
[[maybe_unused]] const Word t0=0x18u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028fa
{
Step s(m,0x7028fa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028fb
{
Step s(m,0x7028fb,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028fc
{
Step s(m,0x7028fc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7028fd
{
Step s(m,0x7028fd,5);
return s.call(0x7028c0,0x701d30,0x702902);
}
L702902:
// guest 0x702902
{
Step s(m,0x702902,3);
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
// guest 0x702905
{
Step s(m,0x702905,1);
return s.ret(0);
}
}
Transfer fn_703640(Machine& m,u32 pc){
switch(pc){
case 0x703640:goto L703640;
case 0x70365d:goto L70365d;
default: throw Fault{Stop::unknown_pc,pc};
}
L703640:
// guest 0x703640
{
Step s(m,0x703640,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x703644
{
Step s(m,0x703644,2);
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
// guest 0x703646
{
Step s(m,0x703646,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L703681;
}
// guest 0x703648
{
Step s(m,0x703648,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70364b
{
Step s(m,0x70364b,5);
s.set_flag(512,less(s.reg(0,4),0xa1eb98u,32));
s.set_flag(516,((s.reg(0,4)^0xa1eb98u^(s.reg(0,4)-0xa1eb98u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1eb98u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1eb98u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x703650
{
Step s(m,0x703650,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703661;
}
// guest 0x703652
{
Step s(m,0x703652,5);
[[maybe_unused]] const Word t0=0x8d0b00u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703657
{
Step s(m,0x703657,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703658
{
Step s(m,0x703658,5);
return s.call(0x703640,0x6df7c0,0x70365d);
}
L70365d:
// guest 0x70365d
{
Step s(m,0x70365d,3);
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
// guest 0x703660
{
Step s(m,0x703660,1);
return s.ret(0);
}
L703661:
// guest 0x703661
{
Step s(m,0x703661,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x703664
{
Step s(m,0x703664,2);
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
// guest 0x703666
{
Step s(m,0x703666,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L703681;
}
// guest 0x703668
{
Step s(m,0x703668,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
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
// guest 0x70366c
{
Step s(m,0x70366c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L703681;
}
// guest 0x70366e
{
Step s(m,0x70366e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x703671
{
Step s(m,0x703671,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x703673
{
Step s(m,0x703673,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70367b;
}
// guest 0x703675
{
Step s(m,0x703675,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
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
// guest 0x703679
{
Step s(m,0x703679,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703681;
}
L70367b:
// guest 0x70367b
{
Step s(m,0x70367b,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x703680
{
Step s(m,0x703680,1);
return s.ret(0);
}
L703681:
// guest 0x703681
{
Step s(m,0x703681,2);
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
// guest 0x703683
{
Step s(m,0x703683,1);
return s.ret(0);
}
}
Transfer fn_7036f0(Machine& m,u32 pc){
switch(pc){
case 0x7036f0:goto L7036f0;
case 0x703701:goto L703701;
default: throw Fault{Stop::unknown_pc,pc};
}
L7036f0:
// guest 0x7036f0
{
Step s(m,0x7036f0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7036f4
{
Step s(m,0x7036f4,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7036f8
{
Step s(m,0x7036f8,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7036fa
{
Step s(m,0x7036fa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7036fb
{
Step s(m,0x7036fb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7036fc
{
Step s(m,0x7036fc,5);
return s.call(0x7036f0,0x707680,0x703701);
}
L703701:
// guest 0x703701
{
Step s(m,0x703701,3);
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
// guest 0x703704
{
Step s(m,0x703704,1);
return s.ret(0);
}
}
Transfer fn_703800(Machine& m,u32 pc){
switch(pc){
case 0x703800:goto L703800;
case 0x70380e:goto L70380e;
case 0x703822:goto L703822;
case 0x703841:goto L703841;
case 0x70384a:goto L70384a;
case 0x703856:goto L703856;
case 0x70385f:goto L70385f;
default: throw Fault{Stop::unknown_pc,pc};
}
L703800:
// guest 0x703800
{
Step s(m,0x703800,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703801
{
Step s(m,0x703801,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x703805
{
Step s(m,0x703805,2);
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
// guest 0x703807
{
Step s(m,0x703807,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703829;
}
// guest 0x703809
{
Step s(m,0x703809,5);
return s.call(0x703800,0x6e0fc0,0x70380e);
}
L70380e:
// guest 0x70380e
{
Step s(m,0x70380e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x703810
{
Step s(m,0x703810,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703825;
}
// guest 0x703812
{
Step s(m,0x703812,5);
s.put(0,4,s.load(0xa18720u,4));
s.retire();
}
// guest 0x703817
{
Step s(m,0x703817,5);
[[maybe_unused]] const Word t0=0x8d6c90u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70381c
{
Step s(m,0x70381c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70381d
{
Step s(m,0x70381d,5);
return s.call(0x703800,0x6e0f80,0x703822);
}
L703822:
// guest 0x703822
{
Step s(m,0x703822,3);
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
L703825:
// guest 0x703825
{
Step s(m,0x703825,2);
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
// guest 0x703827
{
Step s(m,0x703827,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x703828
{
Step s(m,0x703828,1);
return s.ret(0);
}
L703829:
// guest 0x703829
{
Step s(m,0x703829,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70382d
{
Step s(m,0x70382d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70382f
{
Step s(m,0x70382f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70384f;
}
// guest 0x703831
{
Step s(m,0x703831,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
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
// guest 0x703834
{
Step s(m,0x703834,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70384f;
}
// guest 0x703836
{
Step s(m,0x703836,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x70383a
{
Step s(m,0x70383a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70383b
{
Step s(m,0x70383b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70383c
{
Step s(m,0x70383c,5);
return s.call(0x703800,0x6ea240,0x703841);
}
L703841:
// guest 0x703841
{
Step s(m,0x703841,3);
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
// guest 0x703844
{
Step s(m,0x703844,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703845
{
Step s(m,0x703845,5);
return s.call(0x703800,0x703780,0x70384a);
}
L70384a:
// guest 0x70384a
{
Step s(m,0x70384a,3);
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
// guest 0x70384d
{
Step s(m,0x70384d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70384e
{
Step s(m,0x70384e,1);
return s.ret(0);
}
L70384f:
// guest 0x70384f
{
Step s(m,0x70384f,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703851
{
Step s(m,0x703851,5);
return s.call(0x703800,0x6dfd20,0x703856);
}
L703856:
// guest 0x703856
{
Step s(m,0x703856,3);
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
// guest 0x703859
{
Step s(m,0x703859,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70385a
{
Step s(m,0x70385a,5);
return s.call(0x703800,0x703780,0x70385f);
}
L70385f:
// guest 0x70385f
{
Step s(m,0x70385f,3);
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
// guest 0x703862
{
Step s(m,0x703862,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x703863
{
Step s(m,0x703863,1);
return s.ret(0);
}
}
Transfer fn_703870(Machine& m,u32 pc){
switch(pc){
case 0x703870:goto L703870;
case 0x70387e:goto L70387e;
case 0x703892:goto L703892;
case 0x7038b1:goto L7038b1;
case 0x7038ba:goto L7038ba;
case 0x7038c6:goto L7038c6;
case 0x7038cf:goto L7038cf;
default: throw Fault{Stop::unknown_pc,pc};
}
L703870:
// guest 0x703870
{
Step s(m,0x703870,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703871
{
Step s(m,0x703871,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x703875
{
Step s(m,0x703875,2);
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
// guest 0x703877
{
Step s(m,0x703877,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703899;
}
// guest 0x703879
{
Step s(m,0x703879,5);
return s.call(0x703870,0x6e0fc0,0x70387e);
}
L70387e:
// guest 0x70387e
{
Step s(m,0x70387e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x703880
{
Step s(m,0x703880,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703895;
}
// guest 0x703882
{
Step s(m,0x703882,5);
s.put(0,4,s.load(0xa18720u,4));
s.retire();
}
// guest 0x703887
{
Step s(m,0x703887,5);
[[maybe_unused]] const Word t0=0x8d6c90u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70388c
{
Step s(m,0x70388c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70388d
{
Step s(m,0x70388d,5);
return s.call(0x703870,0x6e0f80,0x703892);
}
L703892:
// guest 0x703892
{
Step s(m,0x703892,3);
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
L703895:
// guest 0x703895
{
Step s(m,0x703895,2);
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
// guest 0x703897
{
Step s(m,0x703897,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x703898
{
Step s(m,0x703898,1);
return s.ret(0);
}
L703899:
// guest 0x703899
{
Step s(m,0x703899,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70389d
{
Step s(m,0x70389d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70389f
{
Step s(m,0x70389f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7038bf;
}
// guest 0x7038a1
{
Step s(m,0x7038a1,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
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
// guest 0x7038a4
{
Step s(m,0x7038a4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7038bf;
}
// guest 0x7038a6
{
Step s(m,0x7038a6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7038aa
{
Step s(m,0x7038aa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7038ab
{
Step s(m,0x7038ab,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7038ac
{
Step s(m,0x7038ac,5);
return s.call(0x703870,0x6ea260,0x7038b1);
}
L7038b1:
// guest 0x7038b1
{
Step s(m,0x7038b1,3);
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
// guest 0x7038b4
{
Step s(m,0x7038b4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7038b5
{
Step s(m,0x7038b5,5);
return s.call(0x703870,0x703780,0x7038ba);
}
L7038ba:
// guest 0x7038ba
{
Step s(m,0x7038ba,3);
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
// guest 0x7038bd
{
Step s(m,0x7038bd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7038be
{
Step s(m,0x7038be,1);
return s.ret(0);
}
L7038bf:
// guest 0x7038bf
{
Step s(m,0x7038bf,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7038c1
{
Step s(m,0x7038c1,5);
return s.call(0x703870,0x6dfd20,0x7038c6);
}
L7038c6:
// guest 0x7038c6
{
Step s(m,0x7038c6,3);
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
// guest 0x7038c9
{
Step s(m,0x7038c9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7038ca
{
Step s(m,0x7038ca,5);
return s.call(0x703870,0x703780,0x7038cf);
}
L7038cf:
// guest 0x7038cf
{
Step s(m,0x7038cf,3);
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
// guest 0x7038d2
{
Step s(m,0x7038d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7038d3
{
Step s(m,0x7038d3,1);
return s.ret(0);
}
}
Transfer fn_703aa0(Machine& m,u32 pc){
switch(pc){
case 0x703aa0:goto L703aa0;
case 0x703ac1:goto L703ac1;
default: throw Fault{Stop::unknown_pc,pc};
}
L703aa0:
// guest 0x703aa0
{
Step s(m,0x703aa0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703aa1
{
Step s(m,0x703aa1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703aa2
{
Step s(m,0x703aa2,2);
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
// guest 0x703aa4
{
Step s(m,0x703aa4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(28,4),32));
s.set_flag(516,((t1^s.reg(28,4)^(t1-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(28,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(28,4),32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x703aa6
{
Step s(m,0x703aa6,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x703aa8
{
Step s(m,0x703aa8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L703abb;
}
// guest 0x703aaa
{
Step s(m,0x703aaa,6);
s.put(12,4,s.reg(12,4));
s.retire();
}
L703ab0:
// guest 0x703ab0
{
Step s(m,0x703ab0,3);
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
// guest 0x703ab3
{
Step s(m,0x703ab3,3);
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
// guest 0x703ab6
{
Step s(m,0x703ab6,3);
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
// guest 0x703ab9
{
Step s(m,0x703ab9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703ab0;
}
L703abb:
// guest 0x703abb
{
Step s(m,0x703abb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x703abc
{
Step s(m,0x703abc,5);
return s.call(0x703aa0,0x6dfd20,0x703ac1);
}
L703ac1:
// guest 0x703ac1
{
Step s(m,0x703ac1,3);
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
// guest 0x703ac4
{
Step s(m,0x703ac4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x703ac6
{
Step s(m,0x703ac6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L703ae5;
}
// guest 0x703ac8
{
Step s(m,0x703ac8,2);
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
// guest 0x703aca
{
Step s(m,0x703aca,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L703ae5;
}
// guest 0x703acc
{
Step s(m,0x703acc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfffffffcu,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x703acf
{
Step s(m,0x703acf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
s.put(24,4,t0);
s.retire();
}
L703ad2:
// guest 0x703ad2
{
Step s(m,0x703ad2,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x703ad5
{
Step s(m,0x703ad5,3);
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
// guest 0x703ad8
{
Step s(m,0x703ad8,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x703ada
{
Step s(m,0x703ada,3);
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
// guest 0x703add
{
Step s(m,0x703add,3);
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
// guest 0x703ae0
{
Step s(m,0x703ae0,3);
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
// guest 0x703ae3
{
Step s(m,0x703ae3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L703ad2;
}
L703ae5:
// guest 0x703ae5
{
Step s(m,0x703ae5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x703ae6
{
Step s(m,0x703ae6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x703ae7
{
Step s(m,0x703ae7,1);
return s.ret(0);
}
}
Transfer fn_704020(Machine& m,u32 pc){
switch(pc){
case 0x704020:goto L704020;
case 0x704025:goto L704025;
case 0x704035:goto L704035;
default: throw Fault{Stop::unknown_pc,pc};
}
L704020:
// guest 0x704020
{
Step s(m,0x704020,5);
return s.call(0x704020,0x706da0,0x704025);
}
L704025:
// guest 0x704025
{
Step s(m,0x704025,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x704029
{
Step s(m,0x704029,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70402a
{
Step s(m,0x70402a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70402e
{
Step s(m,0x70402e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70402f
{
Step s(m,0x70402f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x704030
{
Step s(m,0x704030,5);
return s.call(0x704020,0x703f10,0x704035);
}
L704035:
// guest 0x704035
{
Step s(m,0x704035,3);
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
// guest 0x704038
{
Step s(m,0x704038,1);
return s.ret(0);
}
}
Transfer fn_704700(Machine& m,u32 pc){
switch(pc){
case 0x704700:goto L704700;
case 0x70471d:goto L70471d;
case 0x704727:goto L704727;
case 0x704733:goto L704733;
default: throw Fault{Stop::unknown_pc,pc};
}
L704700:
// guest 0x704700
{
Step s(m,0x704700,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x704701
{
Step s(m,0x704701,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x704705
{
Step s(m,0x704705,2);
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
// guest 0x704707
{
Step s(m,0x704707,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L704722;
}
// guest 0x704709
{
Step s(m,0x704709,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1eb98u,32));
s.set_flag(516,((t2^0xa1eb98u^(t2-0xa1eb98u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1eb98u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1eb98u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x704710
{
Step s(m,0x704710,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L704722;
}
// guest 0x704712
{
Step s(m,0x704712,5);
[[maybe_unused]] const Word t0=0x8d0b00u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x704717
{
Step s(m,0x704717,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x704718
{
Step s(m,0x704718,5);
return s.call(0x704700,0x6df7c0,0x70471d);
}
L70471d:
// guest 0x70471d
{
Step s(m,0x70471d,3);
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
// guest 0x704720
{
Step s(m,0x704720,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x704721
{
Step s(m,0x704721,1);
return s.ret(0);
}
L704722:
// guest 0x704722
{
Step s(m,0x704722,5);
return s.call(0x704700,0x706da0,0x704727);
}
L704727:
// guest 0x704727
{
Step s(m,0x704727,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x704728
{
Step s(m,0x704728,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70472d
{
Step s(m,0x70472d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70472e
{
Step s(m,0x70472e,5);
return s.call(0x704700,0x703d00,0x704733);
}
L704733:
// guest 0x704733
{
Step s(m,0x704733,3);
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
// guest 0x704736
{
Step s(m,0x704736,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x704738
{
Step s(m,0x704738,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L704755;
}
// guest 0x70473a
{
Step s(m,0x70473a,2);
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
// guest 0x70473c
{
Step s(m,0x70473c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L704755;
}
// guest 0x70473e
{
Step s(m,0x70473e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x704741
{
Step s(m,0x704741,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x704744
{
Step s(m,0x704744,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x704746
{
Step s(m,0x704746,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L704755;
}
// guest 0x704748
{
Step s(m,0x704748,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x70474c
{
Step s(m,0x70474c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L704755;
}
// guest 0x70474e
{
Step s(m,0x70474e,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x704753
{
Step s(m,0x704753,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x704754
{
Step s(m,0x704754,1);
return s.ret(0);
}
L704755:
// guest 0x704755
{
Step s(m,0x704755,2);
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
// guest 0x704757
{
Step s(m,0x704757,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x704758
{
Step s(m,0x704758,1);
return s.ret(0);
}
}
Transfer fn_705040(Machine& m,u32 pc){
switch(pc){
case 0x705040:goto L705040;
default: throw Fault{Stop::unknown_pc,pc};
}
L705040:
// guest 0x705040
{
Step s(m,0x705040,5);
s.put(0,4,0x7fffffffu);
s.retire();
}
// guest 0x705045
{
Step s(m,0x705045,1);
return s.ret(0);
}
}
Transfer fn_7050a0(Machine& m,u32 pc){
switch(pc){
case 0x7050a0:goto L7050a0;
case 0x7050c9:goto L7050c9;
default: throw Fault{Stop::unknown_pc,pc};
}
L7050a0:
// guest 0x7050a0
{
Step s(m,0x7050a0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7050a1
{
Step s(m,0x7050a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7050a5
{
Step s(m,0x7050a5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7050a8
{
Step s(m,0x7050a8,5);
s.set_flag(512,less(s.reg(0,4),0x105u,32));
s.set_flag(516,((s.reg(0,4)^0x105u^(s.reg(0,4)-0x105u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x105u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x105u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7050ad
{
Step s(m,0x7050ad,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7050bb;
}
// guest 0x7050af
{
Step s(m,0x7050af,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0xa6cd54u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x7050b6
{
Step s(m,0x7050b6,3);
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
// guest 0x7050b9
{
Step s(m,0x7050b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7050ba
{
Step s(m,0x7050ba,1);
return s.ret(0);
}
L7050bb:
// guest 0x7050bb
{
Step s(m,0x7050bb,5);
s.put(0,4,s.load(0xa6d15cu,4));
s.retire();
}
// guest 0x7050c0
{
Step s(m,0x7050c0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7050c2
{
Step s(m,0x7050c2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7050d4;
}
// guest 0x7050c4
{
Step s(m,0x7050c4,5);
return s.call(0x7050a0,0x705050,0x7050c9);
}
L7050c9:
// guest 0x7050c9
{
Step s(m,0x7050c9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7050cb
{
Step s(m,0x7050cb,5);
s.store(0xa6d15cu,4,s.reg(0,4));
s.retire();
}
// guest 0x7050d0
{
Step s(m,0x7050d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7050d4;
}
// guest 0x7050d2
{
Step s(m,0x7050d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7050d3
{
Step s(m,0x7050d3,1);
return s.ret(0);
}
L7050d4:
// guest 0x7050d4
{
Step s(m,0x7050d4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7050d7
{
Step s(m,0x7050d7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7050da
{
Step s(m,0x7050da,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7050dd
{
Step s(m,0x7050dd,6);
s.store(0xa6d15cu,4,s.reg(8,4));
s.retire();
}
// guest 0x7050e3
{
Step s(m,0x7050e3,6);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x7050e9
{
Step s(m,0x7050e9,6);
[[maybe_unused]] const Word t0=0x1u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7050ef
{
Step s(m,0x7050ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7050f0
{
Step s(m,0x7050f0,1);
return s.ret(0);
}
}
Transfer fn_7052c0(Machine& m,u32 pc){
switch(pc){
case 0x7052c0:goto L7052c0;
case 0x7052d9:goto L7052d9;
case 0x7052f6:goto L7052f6;
case 0x705312:goto L705312;
case 0x70531f:goto L70531f;
case 0x70532a:goto L70532a;
default: throw Fault{Stop::unknown_pc,pc};
}
L7052c0:
// guest 0x7052c0
{
Step s(m,0x7052c0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7052c1
{
Step s(m,0x7052c1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7052c5
{
Step s(m,0x7052c5,2);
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
// guest 0x7052c7
{
Step s(m,0x7052c7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7052e1;
}
// guest 0x7052c9
{
Step s(m,0x7052c9,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x7052ce
{
Step s(m,0x7052ce,5);
[[maybe_unused]] const Word t0=0x8d7510u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7052d3
{
Step s(m,0x7052d3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7052d4
{
Step s(m,0x7052d4,5);
return s.call(0x7052c0,0x6e0f80,0x7052d9);
}
L7052d9:
// guest 0x7052d9
{
Step s(m,0x7052d9,3);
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
// guest 0x7052dc
{
Step s(m,0x7052dc,3);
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
// guest 0x7052df
{
Step s(m,0x7052df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7052e0
{
Step s(m,0x7052e0,1);
return s.ret(0);
}
L7052e1:
// guest 0x7052e1
{
Step s(m,0x7052e1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7052e4
{
Step s(m,0x7052e4,5);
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
// guest 0x7052e9
{
Step s(m,0x7052e9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70532f;
}
// guest 0x7052eb
{
Step s(m,0x7052eb,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7052f0
{
Step s(m,0x7052f0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7052f1
{
Step s(m,0x7052f1,5);
return s.call(0x7052c0,0x6d5670,0x7052f6);
}
L7052f6:
// guest 0x7052f6
{
Step s(m,0x7052f6,3);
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
// guest 0x7052f9
{
Step s(m,0x7052f9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7052fb
{
Step s(m,0x7052fb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70532f;
}
// guest 0x7052fd
{
Step s(m,0x7052fd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x705300
{
Step s(m,0x705300,5);
s.set_flag(512,less(s.reg(0,4),0xa1f400u,32));
s.set_flag(516,((s.reg(0,4)^0xa1f400u^(s.reg(0,4)-0xa1f400u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1f400u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1f400u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x705305
{
Step s(m,0x705305,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L705324;
}
// guest 0x705307
{
Step s(m,0x705307,5);
[[maybe_unused]] const Word t0=0xa1f400u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70530c
{
Step s(m,0x70530c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70530d
{
Step s(m,0x70530d,5);
return s.call(0x7052c0,0x6d5670,0x705312);
}
L705312:
// guest 0x705312
{
Step s(m,0x705312,3);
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
// guest 0x705315
{
Step s(m,0x705315,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x705317
{
Step s(m,0x705317,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L705324;
}
// guest 0x705319
{
Step s(m,0x705319,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70531a
{
Step s(m,0x70531a,5);
return s.call(0x7052c0,0x7051a0,0x70531f);
}
L70531f:
// guest 0x70531f
{
Step s(m,0x70531f,3);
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
// guest 0x705322
{
Step s(m,0x705322,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x705323
{
Step s(m,0x705323,1);
return s.ret(0);
}
L705324:
// guest 0x705324
{
Step s(m,0x705324,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x705325
{
Step s(m,0x705325,5);
return s.call(0x7052c0,0x7109d0,0x70532a);
}
L70532a:
// guest 0x70532a
{
Step s(m,0x70532a,3);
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
// guest 0x70532d
{
Step s(m,0x70532d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70532e
{
Step s(m,0x70532e,1);
return s.ret(0);
}
L70532f:
// guest 0x70532f
{
Step s(m,0x70532f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x705332
{
Step s(m,0x705332,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x705333
{
Step s(m,0x705333,1);
return s.ret(0);
}
}
Transfer fn_7056f0(Machine& m,u32 pc){
switch(pc){
case 0x7056f0:goto L7056f0;
case 0x705717:goto L705717;
case 0x705721:goto L705721;
case 0x70572f:goto L70572f;
default: throw Fault{Stop::unknown_pc,pc};
}
L7056f0:
// guest 0x7056f0
{
Step s(m,0x7056f0,3);
s.set_flag(512,less(s.reg(16,4),0x44u,32));
s.set_flag(516,((s.reg(16,4)^0x44u^(s.reg(16,4)-0x44u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x44u,32));
s.put(16,4,sub(s.reg(16,4),0x44u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7056f3
{
Step s(m,0x7056f3,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x7056f8
{
Step s(m,0x7056f8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7056fa
{
Step s(m,0x7056fa,4);
[[maybe_unused]] const Word t0=add(0x40u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7056fe
{
Step s(m,0x7056fe,4);
[[maybe_unused]] const Word t0=add(0x48u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x705702
{
Step s(m,0x705702,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x705705
{
Step s(m,0x705705,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x705706
{
Step s(m,0x705706,5);
[[maybe_unused]] const Word t0=0x8d4fb4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70570b
{
Step s(m,0x70570b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x70570f
{
Step s(m,0x70570f,2);
[[maybe_unused]] const Word t0=0x40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x705711
{
Step s(m,0x705711,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x705712
{
Step s(m,0x705712,5);
return s.call(0x7056f0,0x724fe0,0x705717);
}
L705717:
// guest 0x705717
{
Step s(m,0x705717,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x70571b
{
Step s(m,0x70571b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70571c
{
Step s(m,0x70571c,5);
return s.call(0x7056f0,0x6ecac0,0x705721);
}
L705721:
// guest 0x705721
{
Step s(m,0x705721,4);
[[maybe_unused]] const Word t0=add(0x54u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x705725
{
Step s(m,0x705725,3);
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
// guest 0x705728
{
Step s(m,0x705728,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70572a
{
Step s(m,0x70572a,5);
return s.call(0x7056f0,0x694b8e,0x70572f);
}
L70572f:
// guest 0x70572f
{
Step s(m,0x70572f,3);
s.set_flag(512,carry(s.reg(16,4),0x44u,32));
s.set_flag(516,((s.reg(16,4)^0x44u^(s.reg(16,4)+0x44u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x44u,32));
s.put(16,4,add(s.reg(16,4),0x44u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x705732
{
Step s(m,0x705732,1);
return s.ret(0);
}
}
Transfer fn_706210(Machine& m,u32 pc){
switch(pc){
case 0x706210:goto L706210;
case 0x70622a:goto L70622a;
case 0x70625d:goto L70625d;
case 0x70628b:goto L70628b;
case 0x7062b3:goto L7062b3;
case 0x7062c2:goto L7062c2;
case 0x7062e4:goto L7062e4;
default: throw Fault{Stop::unknown_pc,pc};
}
L706210:
// guest 0x706210
{
Step s(m,0x706210,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706211
{
Step s(m,0x706211,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706215
{
Step s(m,0x706215,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706218
{
Step s(m,0x706218,5);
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
// guest 0x70621d
{
Step s(m,0x70621d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70623f;
}
// guest 0x70621f
{
Step s(m,0x70621f,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706224
{
Step s(m,0x706224,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706225
{
Step s(m,0x706225,5);
return s.call(0x706210,0x6d5670,0x70622a);
}
L70622a:
// guest 0x70622a
{
Step s(m,0x70622a,3);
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
// guest 0x70622d
{
Step s(m,0x70622d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70622f
{
Step s(m,0x70622f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70623f;
}
// guest 0x706231
{
Step s(m,0x706231,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706238
{
Step s(m,0x706238,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x70623d
{
Step s(m,0x70623d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70623e
{
Step s(m,0x70623e,1);
return s.ret(0);
}
L70623f:
// guest 0x70623f
{
Step s(m,0x70623f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706240
{
Step s(m,0x706240,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x706244
{
Step s(m,0x706244,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706247
{
Step s(m,0x706247,5);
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
// guest 0x70624c
{
Step s(m,0x70624c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70624d
{
Step s(m,0x70624d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x706250
{
Step s(m,0x706250,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706274;
}
// guest 0x706252
{
Step s(m,0x706252,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706257
{
Step s(m,0x706257,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706258
{
Step s(m,0x706258,5);
return s.call(0x706210,0x6d5670,0x70625d);
}
L70625d:
// guest 0x70625d
{
Step s(m,0x70625d,3);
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
// guest 0x706260
{
Step s(m,0x706260,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706262
{
Step s(m,0x706262,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706274;
}
// guest 0x706264
{
Step s(m,0x706264,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70626b
{
Step s(m,0x70626b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70626c
{
Step s(m,0x70626c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70626d
{
Step s(m,0x70626d,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x706272
{
Step s(m,0x706272,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706273
{
Step s(m,0x706273,1);
return s.ret(0);
}
L706274:
// guest 0x706274
{
Step s(m,0x706274,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x706277
{
Step s(m,0x706277,2);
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
// guest 0x706279
{
Step s(m,0x706279,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L706294;
}
// guest 0x70627b
{
Step s(m,0x70627b,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x706280
{
Step s(m,0x706280,5);
[[maybe_unused]] const Word t0=0x8d764cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706285
{
Step s(m,0x706285,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706286
{
Step s(m,0x706286,5);
return s.call(0x706210,0x6e0f80,0x70628b);
}
L70628b:
// guest 0x70628b
{
Step s(m,0x70628b,3);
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
// guest 0x70628e
{
Step s(m,0x70628e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70628f
{
Step s(m,0x70628f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x706290
{
Step s(m,0x706290,2);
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
// guest 0x706292
{
Step s(m,0x706292,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706293
{
Step s(m,0x706293,1);
return s.ret(0);
}
L706294:
// guest 0x706294
{
Step s(m,0x706294,2);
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
// guest 0x706296
{
Step s(m,0x706296,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7062c9;
}
// guest 0x706298
{
Step s(m,0x706298,2);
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
// guest 0x70629a
{
Step s(m,0x70629a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7062c9;
}
// guest 0x70629c
{
Step s(m,0x70629c,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x20u,32));
s.set_flag(516,((t0^0x20u^(t0-0x20u))>>4)&1);
s.set_flag(523,sborrow(t0,0x20u,32));
[[maybe_unused]] const Word t3=sub(t0,0x20u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x70629f
{
Step s(m,0x70629f,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7062ba;
}
// guest 0x7062a1
{
Step s(m,0x7062a1,2);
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
// guest 0x7062a3
{
Step s(m,0x7062a3,2);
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
// guest 0x7062a5
{
Step s(m,0x7062a5,3);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
s.put(4,1,t0);
s.retire();
}
// guest 0x7062a8
{
Step s(m,0x7062a8,3);
s.set_flag(512,less(s.reg(4,4),0x1u,32));
s.set_flag(516,((s.reg(4,4)^0x1u^(s.reg(4,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x1u,32));
s.put(4,4,sub(s.reg(4,4),0x1u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7062ab
{
Step s(m,0x7062ab,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x7062ad
{
Step s(m,0x7062ad,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7062ae
{
Step s(m,0x7062ae,5);
return s.call(0x706210,0x7050a0,0x7062b3);
}
L7062b3:
// guest 0x7062b3
{
Step s(m,0x7062b3,3);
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
// guest 0x7062b6
{
Step s(m,0x7062b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7062b7
{
Step s(m,0x7062b7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7062b8
{
Step s(m,0x7062b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7062b9
{
Step s(m,0x7062b9,1);
return s.ret(0);
}
L7062ba:
// guest 0x7062ba
{
Step s(m,0x7062ba,2);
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
// guest 0x7062bc
{
Step s(m,0x7062bc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7062bd
{
Step s(m,0x7062bd,5);
return s.call(0x706210,0x7050a0,0x7062c2);
}
L7062c2:
// guest 0x7062c2
{
Step s(m,0x7062c2,3);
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
// guest 0x7062c5
{
Step s(m,0x7062c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7062c6
{
Step s(m,0x7062c6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7062c7
{
Step s(m,0x7062c7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7062c8
{
Step s(m,0x7062c8,1);
return s.ret(0);
}
L7062c9:
// guest 0x7062c9
{
Step s(m,0x7062c9,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1e7e8u,32));
s.set_flag(516,((t2^0xa1e7e8u^(t2-0xa1e7e8u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1e7e8u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1e7e8u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7062d0
{
Step s(m,0x7062d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7062db;
}
// guest 0x7062d2
{
Step s(m,0x7062d2,3);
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
// guest 0x7062d5
{
Step s(m,0x7062d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7062d6
{
Step s(m,0x7062d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7062d7
{
Step s(m,0x7062d7,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7062d9
{
Step s(m,0x7062d9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7062da
{
Step s(m,0x7062da,1);
return s.ret(0);
}
L7062db:
// guest 0x7062db
{
Step s(m,0x7062db,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7062de
{
Step s(m,0x7062de,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7062df
{
Step s(m,0x7062df,5);
return s.call(0x706210,0x7050a0,0x7062e4);
}
L7062e4:
// guest 0x7062e4
{
Step s(m,0x7062e4,3);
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
// guest 0x7062e7
{
Step s(m,0x7062e7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7062e8
{
Step s(m,0x7062e8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7062e9
{
Step s(m,0x7062e9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7062ea
{
Step s(m,0x7062ea,1);
return s.ret(0);
}
}
Transfer fn_7062f0(Machine& m,u32 pc){
switch(pc){
case 0x7062f0:goto L7062f0;
case 0x70630a:goto L70630a;
case 0x70633c:goto L70633c;
case 0x70635d:goto L70635d;
default: throw Fault{Stop::unknown_pc,pc};
}
L7062f0:
// guest 0x7062f0
{
Step s(m,0x7062f0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7062f1
{
Step s(m,0x7062f1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7062f5
{
Step s(m,0x7062f5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7062f8
{
Step s(m,0x7062f8,5);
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
// guest 0x7062fd
{
Step s(m,0x7062fd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70631f;
}
// guest 0x7062ff
{
Step s(m,0x7062ff,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706304
{
Step s(m,0x706304,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706305
{
Step s(m,0x706305,5);
return s.call(0x7062f0,0x6d5670,0x70630a);
}
L70630a:
// guest 0x70630a
{
Step s(m,0x70630a,3);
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
// guest 0x70630d
{
Step s(m,0x70630d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70630f
{
Step s(m,0x70630f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70631f;
}
// guest 0x706311
{
Step s(m,0x706311,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706318
{
Step s(m,0x706318,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x70631d
{
Step s(m,0x70631d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70631e
{
Step s(m,0x70631e,1);
return s.ret(0);
}
L70631f:
// guest 0x70631f
{
Step s(m,0x70631f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706322
{
Step s(m,0x706322,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706323
{
Step s(m,0x706323,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x706327
{
Step s(m,0x706327,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70632a
{
Step s(m,0x70632a,5);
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
// guest 0x70632f
{
Step s(m,0x70632f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706352;
}
// guest 0x706331
{
Step s(m,0x706331,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706336
{
Step s(m,0x706336,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706337
{
Step s(m,0x706337,5);
return s.call(0x7062f0,0x6d5670,0x70633c);
}
L70633c:
// guest 0x70633c
{
Step s(m,0x70633c,3);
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
// guest 0x70633f
{
Step s(m,0x70633f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706341
{
Step s(m,0x706341,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706352;
}
// guest 0x706343
{
Step s(m,0x706343,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70634a
{
Step s(m,0x70634a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70634b
{
Step s(m,0x70634b,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x706350
{
Step s(m,0x706350,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706351
{
Step s(m,0x706351,1);
return s.ret(0);
}
L706352:
// guest 0x706352
{
Step s(m,0x706352,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706355
{
Step s(m,0x706355,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706357
{
Step s(m,0x706357,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706358
{
Step s(m,0x706358,5);
return s.call(0x7062f0,0x7050a0,0x70635d);
}
L70635d:
// guest 0x70635d
{
Step s(m,0x70635d,3);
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
// guest 0x706360
{
Step s(m,0x706360,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x706361
{
Step s(m,0x706361,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706362
{
Step s(m,0x706362,1);
return s.ret(0);
}
}
Transfer fn_706370(Machine& m,u32 pc){
switch(pc){
case 0x706370:goto L706370;
case 0x70638a:goto L70638a;
case 0x7063bc:goto L7063bc;
case 0x7063dd:goto L7063dd;
default: throw Fault{Stop::unknown_pc,pc};
}
L706370:
// guest 0x706370
{
Step s(m,0x706370,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706371
{
Step s(m,0x706371,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706375
{
Step s(m,0x706375,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706378
{
Step s(m,0x706378,5);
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
// guest 0x70637d
{
Step s(m,0x70637d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70639f;
}
// guest 0x70637f
{
Step s(m,0x70637f,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706384
{
Step s(m,0x706384,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706385
{
Step s(m,0x706385,5);
return s.call(0x706370,0x6d5670,0x70638a);
}
L70638a:
// guest 0x70638a
{
Step s(m,0x70638a,3);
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
// guest 0x70638d
{
Step s(m,0x70638d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70638f
{
Step s(m,0x70638f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70639f;
}
// guest 0x706391
{
Step s(m,0x706391,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706398
{
Step s(m,0x706398,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x70639d
{
Step s(m,0x70639d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70639e
{
Step s(m,0x70639e,1);
return s.ret(0);
}
L70639f:
// guest 0x70639f
{
Step s(m,0x70639f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7063a2
{
Step s(m,0x7063a2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7063a3
{
Step s(m,0x7063a3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7063a7
{
Step s(m,0x7063a7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7063aa
{
Step s(m,0x7063aa,5);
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
// guest 0x7063af
{
Step s(m,0x7063af,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7063d2;
}
// guest 0x7063b1
{
Step s(m,0x7063b1,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7063b6
{
Step s(m,0x7063b6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7063b7
{
Step s(m,0x7063b7,5);
return s.call(0x706370,0x6d5670,0x7063bc);
}
L7063bc:
// guest 0x7063bc
{
Step s(m,0x7063bc,3);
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
// guest 0x7063bf
{
Step s(m,0x7063bf,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7063c1
{
Step s(m,0x7063c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7063d2;
}
// guest 0x7063c3
{
Step s(m,0x7063c3,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7063ca
{
Step s(m,0x7063ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7063cb
{
Step s(m,0x7063cb,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x7063d0
{
Step s(m,0x7063d0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7063d1
{
Step s(m,0x7063d1,1);
return s.ret(0);
}
L7063d2:
// guest 0x7063d2
{
Step s(m,0x7063d2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7063d5
{
Step s(m,0x7063d5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7063d7
{
Step s(m,0x7063d7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7063d8
{
Step s(m,0x7063d8,5);
return s.call(0x706370,0x7050a0,0x7063dd);
}
L7063dd:
// guest 0x7063dd
{
Step s(m,0x7063dd,3);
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
// guest 0x7063e0
{
Step s(m,0x7063e0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7063e1
{
Step s(m,0x7063e1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7063e2
{
Step s(m,0x7063e2,1);
return s.ret(0);
}
}
Transfer fn_7063f0(Machine& m,u32 pc){
switch(pc){
case 0x7063f0:goto L7063f0;
case 0x70640a:goto L70640a;
case 0x70643c:goto L70643c;
case 0x70645d:goto L70645d;
default: throw Fault{Stop::unknown_pc,pc};
}
L7063f0:
// guest 0x7063f0
{
Step s(m,0x7063f0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7063f1
{
Step s(m,0x7063f1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7063f5
{
Step s(m,0x7063f5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7063f8
{
Step s(m,0x7063f8,5);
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
// guest 0x7063fd
{
Step s(m,0x7063fd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70641f;
}
// guest 0x7063ff
{
Step s(m,0x7063ff,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706404
{
Step s(m,0x706404,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706405
{
Step s(m,0x706405,5);
return s.call(0x7063f0,0x6d5670,0x70640a);
}
L70640a:
// guest 0x70640a
{
Step s(m,0x70640a,3);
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
// guest 0x70640d
{
Step s(m,0x70640d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70640f
{
Step s(m,0x70640f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70641f;
}
// guest 0x706411
{
Step s(m,0x706411,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706418
{
Step s(m,0x706418,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x70641d
{
Step s(m,0x70641d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70641e
{
Step s(m,0x70641e,1);
return s.ret(0);
}
L70641f:
// guest 0x70641f
{
Step s(m,0x70641f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706422
{
Step s(m,0x706422,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706423
{
Step s(m,0x706423,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x706427
{
Step s(m,0x706427,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70642a
{
Step s(m,0x70642a,5);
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
// guest 0x70642f
{
Step s(m,0x70642f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706452;
}
// guest 0x706431
{
Step s(m,0x706431,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706436
{
Step s(m,0x706436,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706437
{
Step s(m,0x706437,5);
return s.call(0x7063f0,0x6d5670,0x70643c);
}
L70643c:
// guest 0x70643c
{
Step s(m,0x70643c,3);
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
// guest 0x70643f
{
Step s(m,0x70643f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706441
{
Step s(m,0x706441,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706452;
}
// guest 0x706443
{
Step s(m,0x706443,7);
s.set_flag(512,carry(s.load(0xa16480u,4),0x1u,32));
s.set_flag(516,((s.load(0xa16480u,4)^0x1u^(s.load(0xa16480u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa16480u,4),0x1u,32));
s.store(0xa16480u,4,add(s.load(0xa16480u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa16480u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa16480u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa16480u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70644a
{
Step s(m,0x70644a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70644b
{
Step s(m,0x70644b,5);
s.put(0,4,0xa16480u);
s.retire();
}
// guest 0x706450
{
Step s(m,0x706450,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706451
{
Step s(m,0x706451,1);
return s.ret(0);
}
L706452:
// guest 0x706452
{
Step s(m,0x706452,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706455
{
Step s(m,0x706455,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706457
{
Step s(m,0x706457,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706458
{
Step s(m,0x706458,5);
return s.call(0x7063f0,0x7050a0,0x70645d);
}
L70645d:
// guest 0x70645d
{
Step s(m,0x70645d,3);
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
// guest 0x706460
{
Step s(m,0x706460,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x706461
{
Step s(m,0x706461,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706462
{
Step s(m,0x706462,1);
return s.ret(0);
}
}
Transfer fn_706470(Machine& m,u32 pc){
switch(pc){
case 0x706470:goto L706470;
case 0x70648c:goto L70648c;
default: throw Fault{Stop::unknown_pc,pc};
}
L706470:
// guest 0x706470
{
Step s(m,0x706470,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706471
{
Step s(m,0x706471,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706475
{
Step s(m,0x706475,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x706477
{
Step s(m,0x706477,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70647a
{
Step s(m,0x70647a,5);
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
// guest 0x70647f
{
Step s(m,0x70647f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70649a;
}
// guest 0x706481
{
Step s(m,0x706481,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706486
{
Step s(m,0x706486,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706487
{
Step s(m,0x706487,5);
return s.call(0x706470,0x6d5670,0x70648c);
}
L70648c:
// guest 0x70648c
{
Step s(m,0x70648c,3);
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
// guest 0x70648f
{
Step s(m,0x70648f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706491
{
Step s(m,0x706491,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70649a;
}
// guest 0x706493
{
Step s(m,0x706493,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x706498
{
Step s(m,0x706498,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706499
{
Step s(m,0x706499,1);
return s.ret(0);
}
L70649a:
// guest 0x70649a
{
Step s(m,0x70649a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70649e
{
Step s(m,0x70649e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7064a0
{
Step s(m,0x7064a0,3);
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
// guest 0x7064a3
{
Step s(m,0x7064a3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7064a5
{
Step s(m,0x7064a5,3);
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
// guest 0x7064a8
{
Step s(m,0x7064a8,2);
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
// guest 0x7064aa
{
Step s(m,0x7064aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7064ab
{
Step s(m,0x7064ab,1);
return s.ret(0);
}
}
Transfer fn_706500(Machine& m,u32 pc){
switch(pc){
case 0x706500:goto L706500;
case 0x706546:goto L706546;
case 0x706552:goto L706552;
case 0x706560:goto L706560;
default: throw Fault{Stop::unknown_pc,pc};
}
L706500:
// guest 0x706500
{
Step s(m,0x706500,3);
s.set_flag(512,less(s.reg(16,4),0x68u,32));
s.set_flag(516,((s.reg(16,4)^0x68u^(s.reg(16,4)-0x68u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x68u,32));
s.put(16,4,sub(s.reg(16,4),0x68u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706503
{
Step s(m,0x706503,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x706508
{
Step s(m,0x706508,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70650a
{
Step s(m,0x70650a,4);
[[maybe_unused]] const Word t0=add(0x64u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70650e
{
Step s(m,0x70650e,4);
[[maybe_unused]] const Word t0=add(0x6cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706512
{
Step s(m,0x706512,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706515
{
Step s(m,0x706515,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706517
{
Step s(m,0x706517,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70652a;
}
// guest 0x706519
{
Step s(m,0x706519,2);
s.set_flag(512,not_equal(s.reg(0,4),0x0u,32));
s.set_flag(516,((0x0u^s.reg(0,4)^(0x0u-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(0x0u,s.reg(0,4),32));
s.put(0,4,negate(s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70651b
{
Step s(m,0x70651b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70651c
{
Step s(m,0x70651c,5);
[[maybe_unused]] const Word t0=0x8d766cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706521
{
Step s(m,0x706521,2);
[[maybe_unused]] const Word t0=0x64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706523
{
Step s(m,0x706523,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x706527
{
Step s(m,0x706527,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706528
{
Step s(m,0x706528,2);
s.retire();
goto L706541;
}
L70652a:
// guest 0x70652a
{
Step s(m,0x70652a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706534;
}
// guest 0x70652c
{
Step s(m,0x70652c,6);
[[maybe_unused]] const Word t0=0x30u;
s.store(s.reg(16,4),2,t0);
s.retire();
}
// guest 0x706532
{
Step s(m,0x706532,2);
s.retire();
goto L706549;
}
L706534:
// guest 0x706534
{
Step s(m,0x706534,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706535
{
Step s(m,0x706535,5);
[[maybe_unused]] const Word t0=0x8d7664u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70653a
{
Step s(m,0x70653a,2);
[[maybe_unused]] const Word t0=0x64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70653c
{
Step s(m,0x70653c,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x706540
{
Step s(m,0x706540,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L706541:
// guest 0x706541
{
Step s(m,0x706541,5);
return s.call(0x706500,0x724fe0,0x706546);
}
L706546:
// guest 0x706546
{
Step s(m,0x706546,3);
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
L706549:
// guest 0x706549
{
Step s(m,0x706549,3);
s.put(8,4,s.reg(16,4));
s.retire();
}
// guest 0x70654c
{
Step s(m,0x70654c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70654d
{
Step s(m,0x70654d,5);
return s.call(0x706500,0x6ecac0,0x706552);
}
L706552:
// guest 0x706552
{
Step s(m,0x706552,4);
[[maybe_unused]] const Word t0=add(0x68u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x706556
{
Step s(m,0x706556,3);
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
// guest 0x706559
{
Step s(m,0x706559,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70655b
{
Step s(m,0x70655b,5);
return s.call(0x706500,0x694b8e,0x706560);
}
L706560:
// guest 0x706560
{
Step s(m,0x706560,3);
s.set_flag(512,carry(s.reg(16,4),0x68u,32));
s.set_flag(516,((s.reg(16,4)^0x68u^(s.reg(16,4)+0x68u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x68u,32));
s.put(16,4,add(s.reg(16,4),0x68u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706563
{
Step s(m,0x706563,1);
return s.ret(0);
}
}
Transfer fn_706570(Machine& m,u32 pc){
switch(pc){
case 0x706570:goto L706570;
case 0x7065ac:goto L7065ac;
case 0x7065b9:goto L7065b9;
case 0x7065c7:goto L7065c7;
default: throw Fault{Stop::unknown_pc,pc};
}
L706570:
// guest 0x706570
{
Step s(m,0x706570,3);
s.set_flag(512,less(s.reg(16,4),0x68u,32));
s.set_flag(516,((s.reg(16,4)^0x68u^(s.reg(16,4)-0x68u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x68u,32));
s.put(16,4,sub(s.reg(16,4),0x68u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x706573
{
Step s(m,0x706573,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x706578
{
Step s(m,0x706578,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70657a
{
Step s(m,0x70657a,4);
[[maybe_unused]] const Word t0=add(0x64u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70657e
{
Step s(m,0x70657e,4);
[[maybe_unused]] const Word t0=add(0x6cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706582
{
Step s(m,0x706582,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706585
{
Step s(m,0x706585,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706587
{
Step s(m,0x706587,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70659a;
}
// guest 0x706589
{
Step s(m,0x706589,2);
s.set_flag(512,not_equal(s.reg(0,4),0x0u,32));
s.set_flag(516,((0x0u^s.reg(0,4)^(0x0u-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(0x0u,s.reg(0,4),32));
s.put(0,4,negate(s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70658b
{
Step s(m,0x70658b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70658c
{
Step s(m,0x70658c,5);
[[maybe_unused]] const Word t0=0x8d767cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706591
{
Step s(m,0x706591,2);
[[maybe_unused]] const Word t0=0x64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706593
{
Step s(m,0x706593,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x706597
{
Step s(m,0x706597,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706598
{
Step s(m,0x706598,2);
s.retire();
goto L7065a7;
}
L70659a:
// guest 0x70659a
{
Step s(m,0x70659a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70659b
{
Step s(m,0x70659b,5);
[[maybe_unused]] const Word t0=0x8d7674u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7065a0
{
Step s(m,0x7065a0,2);
[[maybe_unused]] const Word t0=0x64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7065a2
{
Step s(m,0x7065a2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7065a6
{
Step s(m,0x7065a6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L7065a7:
// guest 0x7065a7
{
Step s(m,0x7065a7,5);
return s.call(0x706570,0x724fe0,0x7065ac);
}
L7065ac:
// guest 0x7065ac
{
Step s(m,0x7065ac,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7065b0
{
Step s(m,0x7065b0,3);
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
// guest 0x7065b3
{
Step s(m,0x7065b3,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7065b4
{
Step s(m,0x7065b4,5);
return s.call(0x706570,0x6ecac0,0x7065b9);
}
L7065b9:
// guest 0x7065b9
{
Step s(m,0x7065b9,4);
[[maybe_unused]] const Word t0=add(0x68u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7065bd
{
Step s(m,0x7065bd,3);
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
// guest 0x7065c0
{
Step s(m,0x7065c0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),s.reg(16,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7065c2
{
Step s(m,0x7065c2,5);
return s.call(0x706570,0x694b8e,0x7065c7);
}
L7065c7:
// guest 0x7065c7
{
Step s(m,0x7065c7,3);
s.set_flag(512,carry(s.reg(16,4),0x68u,32));
s.set_flag(516,((s.reg(16,4)^0x68u^(s.reg(16,4)+0x68u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x68u,32));
s.put(16,4,add(s.reg(16,4),0x68u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7065ca
{
Step s(m,0x7065ca,1);
return s.ret(0);
}
}
Transfer fn_706b60(Machine& m,u32 pc){
switch(pc){
case 0x706b60:goto L706b60;
case 0x706b6e:goto L706b6e;
case 0x706b7b:goto L706b7b;
case 0x706b83:goto L706b83;
default: throw Fault{Stop::unknown_pc,pc};
}
L706b60:
// guest 0x706b60
{
Step s(m,0x706b60,7);
[[maybe_unused]] const Word t0=s.load(0xa6d260u,4);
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
// guest 0x706b67
{
Step s(m,0x706b67,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706b88;
}
// guest 0x706b69
{
Step s(m,0x706b69,5);
return s.call(0x706b60,0x74f6a0,0x706b6e);
}
L706b6e:
// guest 0x706b6e
{
Step s(m,0x706b6e,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706b70
{
Step s(m,0x706b70,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706b71
{
Step s(m,0x706b71,5);
s.store(0xa6d260u,4,s.reg(0,4));
s.retire();
}
// guest 0x706b76
{
Step s(m,0x706b76,5);
return s.call(0x706b60,0x74f540,0x706b7b);
}
L706b7b:
// guest 0x706b7b
{
Step s(m,0x706b7b,3);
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
// guest 0x706b7e
{
Step s(m,0x706b7e,5);
return s.call(0x706b60,0x74f680,0x706b83);
}
L706b83:
// guest 0x706b83
{
Step s(m,0x706b83,5);
s.store(0xa6d264u,4,s.reg(0,4));
s.retire();
}
L706b88:
// guest 0x706b88
{
Step s(m,0x706b88,1);
return s.ret(0);
}
}
Transfer fn_706b90(Machine& m,u32 pc){
switch(pc){
case 0x706b90:goto L706b90;
case 0x706b9b:goto L706b9b;
default: throw Fault{Stop::unknown_pc,pc};
}
L706b90:
// guest 0x706b90
{
Step s(m,0x706b90,5);
s.put(0,4,s.load(0xa6d260u,4));
s.retire();
}
// guest 0x706b95
{
Step s(m,0x706b95,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706b96
{
Step s(m,0x706b96,5);
return s.call(0x706b90,0x74f570,0x706b9b);
}
L706b9b:
// guest 0x706b9b
{
Step s(m,0x706b9b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x706b9c
{
Step s(m,0x706b9c,1);
return s.ret(0);
}
}
Transfer fn_706be0(Machine& m,u32 pc){
switch(pc){
case 0x706be0:goto L706be0;
case 0x706be8:goto L706be8;
case 0x706bfb:goto L706bfb;
case 0x706c0d:goto L706c0d;
default: throw Fault{Stop::unknown_pc,pc};
}
L706be0:
// guest 0x706be0
{
Step s(m,0x706be0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706be1
{
Step s(m,0x706be1,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706be3
{
Step s(m,0x706be3,5);
return s.call(0x706be0,0x7158b0,0x706be8);
}
L706be8:
// guest 0x706be8
{
Step s(m,0x706be8,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x706bea
{
Step s(m,0x706bea,3);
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
// guest 0x706bed
{
Step s(m,0x706bed,2);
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
// guest 0x706bef
{
Step s(m,0x706bef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706bfe;
}
// guest 0x706bf1
{
Step s(m,0x706bf1,5);
[[maybe_unused]] const Word t0=0x8d7784u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706bf6
{
Step s(m,0x706bf6,5);
return s.call(0x706be0,0x6e86f0,0x706bfb);
}
L706bfb:
// guest 0x706bfb
{
Step s(m,0x706bfb,3);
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
L706bfe:
// guest 0x706bfe
{
Step s(m,0x706bfe,5);
s.put(0,4,s.load(0xa6d260u,4));
s.retire();
}
// guest 0x706c03
{
Step s(m,0x706c03,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706c05
{
Step s(m,0x706c05,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706c10;
}
// guest 0x706c07
{
Step s(m,0x706c07,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706c08
{
Step s(m,0x706c08,5);
return s.call(0x706be0,0x74f570,0x706c0d);
}
L706c0d:
// guest 0x706c0d
{
Step s(m,0x706c0d,3);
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
L706c10:
// guest 0x706c10
{
Step s(m,0x706c10,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x706c12
{
Step s(m,0x706c12,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706c13
{
Step s(m,0x706c13,1);
return s.ret(0);
}
}
Transfer fn_706c70(Machine& m,u32 pc){
switch(pc){
case 0x706c70:goto L706c70;
default: throw Fault{Stop::unknown_pc,pc};
}
L706c70:
// guest 0x706c70
{
Step s(m,0x706c70,5);
s.put(0,4,s.load(0xa6d274u,4));
s.retire();
}
// guest 0x706c75
{
Step s(m,0x706c75,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706c77
{
Step s(m,0x706c77,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706c7d;
}
// guest 0x706c79
{
Step s(m,0x706c79,3);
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
// guest 0x706c7c
{
Step s(m,0x706c7c,1);
return s.ret(0);
}
L706c7d:
// guest 0x706c7d
{
Step s(m,0x706c7d,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x706c82
{
Step s(m,0x706c82,6);
s.store(0xa6d274u,4,s.reg(8,4));
s.retire();
}
// guest 0x706c88
{
Step s(m,0x706c88,6);
s.put(4,4,s.load(0xa6d26cu,4));
s.retire();
}
// guest 0x706c8e
{
Step s(m,0x706c8e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x706c91
{
Step s(m,0x706c91,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x8000001fu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706c96
{
Step s(m,0x706c96,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706c97
{
Step s(m,0x706c97,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706c9e;
}
// guest 0x706c99
{
Step s(m,0x706c99,1);
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x1u,32));
s.put(0,4,sub(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t4=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t5=popcount(t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,8);
s.set_flag(514,equal(t6,0x0u,8));
s.retire();
}
// guest 0x706c9a
{
Step s(m,0x706c9a,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffe0u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706c9d
{
Step s(m,0x706c9d,1);
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1u,32));
s.put(0,4,add(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t4=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t5=popcount(t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,8);
s.set_flag(514,equal(t6,0x0u,8));
s.retire();
}
L706c9e:
// guest 0x706c9e
{
Step s(m,0x706c9e,6);
s.put(24,4,s.load(0xa6d268u,4));
s.retire();
}
// guest 0x706ca4
{
Step s(m,0x706ca4,2);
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
// guest 0x706ca6
{
Step s(m,0x706ca6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L706cb7;
}
// guest 0x706ca8
{
Step s(m,0x706ca8,10);
s.store(0xa6d274u,4,0x0u);
s.retire();
}
// guest 0x706cb2
{
Step s(m,0x706cb2,3);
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
// guest 0x706cb5
{
Step s(m,0x706cb5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706cb6
{
Step s(m,0x706cb6,1);
return s.ret(0);
}
L706cb7:
// guest 0x706cb7
{
Step s(m,0x706cb7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706cbb
{
Step s(m,0x706cbb,7);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0xa6d160u,t0,32);
[[maybe_unused]] const Word t2=s.reg(24,4);
s.store(t1,4,t2);
s.retire();
}
// guest 0x706cc2
{
Step s(m,0x706cc2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x706cc6
{
Step s(m,0x706cc6,7);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0xa6d164u,t0,32);
[[maybe_unused]] const Word t2=s.reg(24,4);
s.store(t1,4,t2);
s.retire();
}
// guest 0x706ccd
{
Step s(m,0x706ccd,5);
s.store(0xa6d26cu,4,s.reg(0,4));
s.retire();
}
// guest 0x706cd2
{
Step s(m,0x706cd2,2);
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
// guest 0x706cd4
{
Step s(m,0x706cd4,5);
s.store(0xa1e8b4u,4,s.reg(0,4));
s.retire();
}
// guest 0x706cd9
{
Step s(m,0x706cd9,6);
s.store(0xa6d270u,4,s.reg(8,4));
s.retire();
}
// guest 0x706cdf
{
Step s(m,0x706cdf,5);
s.store(0xa6d274u,4,s.reg(0,4));
s.retire();
}
// guest 0x706ce4
{
Step s(m,0x706ce4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706ce5
{
Step s(m,0x706ce5,1);
return s.ret(0);
}
}
Transfer fn_706da0(Machine& m,u32 pc){
switch(pc){
case 0x706da0:goto L706da0;
default: throw Fault{Stop::unknown_pc,pc};
}
L706da0:
// guest 0x706da0
{
Step s(m,0x706da0,5);
s.put(0,4,s.load(0xa1e8a8u,4));
s.retire();
}
// guest 0x706da5
{
Step s(m,0x706da5,1);
return s.ret(0);
}
}
Transfer fn_706dc0(Machine& m,u32 pc){
switch(pc){
case 0x706dc0:goto L706dc0;
case 0x706dcc:goto L706dcc;
case 0x706de4:goto L706de4;
case 0x706e15:goto L706e15;
default: throw Fault{Stop::unknown_pc,pc};
}
L706dc0:
// guest 0x706dc0
{
Step s(m,0x706dc0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706dc1
{
Step s(m,0x706dc1,6);
s.put(24,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x706dc7
{
Step s(m,0x706dc7,5);
return s.call(0x706dc0,0x6e8800,0x706dcc);
}
L706dcc:
// guest 0x706dcc
{
Step s(m,0x706dcc,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x706dce
{
Step s(m,0x706dce,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L706dec;
}
// guest 0x706dd0
{
Step s(m,0x706dd0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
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
// guest 0x706dd4
{
Step s(m,0x706dd4,5);
s.put(0,4,s.load(0xa188a8u,4));
s.retire();
}
// guest 0x706dd9
{
Step s(m,0x706dd9,5);
[[maybe_unused]] const Word t0=0x8d77ecu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706dde
{
Step s(m,0x706dde,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706ddf
{
Step s(m,0x706ddf,5);
return s.call(0x706dc0,0x6e0f80,0x706de4);
}
L706de4:
// guest 0x706de4
{
Step s(m,0x706de4,3);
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
// guest 0x706de7
{
Step s(m,0x706de7,3);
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
// guest 0x706dea
{
Step s(m,0x706dea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706deb
{
Step s(m,0x706deb,1);
return s.ret(0);
}
L706dec:
// guest 0x706dec
{
Step s(m,0x706dec,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x706def
{
Step s(m,0x706def,6);
s.put(4,4,s.load(0xa1e8a8u,4));
s.retire();
}
// guest 0x706df5
{
Step s(m,0x706df5,2);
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
// guest 0x706df7
{
Step s(m,0x706df7,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L706e1d;
}
// guest 0x706df9
{
Step s(m,0x706df9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x706dfd
{
Step s(m,0x706dfd,3);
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
// guest 0x706e00
{
Step s(m,0x706e00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706e01
{
Step s(m,0x706e01,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x706e04
{
Step s(m,0x706e04,6);
s.put(8,4,s.load(0xa175e0u,4));
s.retire();
}
// guest 0x706e0a
{
Step s(m,0x706e0a,5);
[[maybe_unused]] const Word t0=0x8d77c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706e0f
{
Step s(m,0x706e0f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x706e10
{
Step s(m,0x706e10,5);
return s.call(0x706dc0,0x6e15d0,0x706e15);
}
L706e15:
// guest 0x706e15
{
Step s(m,0x706e15,3);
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
// guest 0x706e18
{
Step s(m,0x706e18,3);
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
// guest 0x706e1b
{
Step s(m,0x706e1b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706e1c
{
Step s(m,0x706e1c,1);
return s.ret(0);
}
L706e1d:
// guest 0x706e1d
{
Step s(m,0x706e1d,6);
s.store(0xa1e8acu,4,s.reg(4,4));
s.retire();
}
// guest 0x706e23
{
Step s(m,0x706e23,2);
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
// guest 0x706e25
{
Step s(m,0x706e25,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x706e26
{
Step s(m,0x706e26,1);
return s.ret(0);
}
}
Transfer fn_707430(Machine& m,u32 pc){
switch(pc){
case 0x707430:goto L707430;
case 0x707469:goto L707469;
case 0x70748c:goto L70748c;
case 0x7074ad:goto L7074ad;
default: throw Fault{Stop::unknown_pc,pc};
}
L707430:
// guest 0x707430
{
Step s(m,0x707430,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x707433
{
Step s(m,0x707433,3);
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
// guest 0x707436
{
Step s(m,0x707436,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707437
{
Step s(m,0x707437,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x70743b
{
Step s(m,0x70743b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70743c
{
Step s(m,0x70743c,2);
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
// guest 0x70743e
{
Step s(m,0x70743e,2);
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
// guest 0x707440
{
Step s(m,0x707440,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70747d;
}
// guest 0x707442
{
Step s(m,0x707442,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x707446
{
Step s(m,0x707446,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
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
// guest 0x707448
{
Step s(m,0x707448,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70747d;
}
// guest 0x70744a
{
Step s(m,0x70744a,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70744e
{
Step s(m,0x70744e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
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
// guest 0x707450
{
Step s(m,0x707450,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L7074c2;
}
// guest 0x707452
{
Step s(m,0x707452,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x707456
{
Step s(m,0x707456,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707457
{
Step s(m,0x707457,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707458
{
Step s(m,0x707458,5);
s.put(4,4,0xa163b8u);
s.retire();
}
// guest 0x70745d
{
Step s(m,0x70745d,5);
s.put(8,4,0x2u);
s.retire();
}
// guest 0x707462
{
Step s(m,0x707462,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x707464
{
Step s(m,0x707464,5);
return s.call(0x707430,0x7073e0,0x707469);
}
L707469:
// guest 0x707469
{
Step s(m,0x707469,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70746c
{
Step s(m,0x70746c,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x707470
{
Step s(m,0x707470,3);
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
// guest 0x707473
{
Step s(m,0x707473,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x707475
{
Step s(m,0x707475,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x707476
{
Step s(m,0x707476,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x707478
{
Step s(m,0x707478,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x707479
{
Step s(m,0x707479,3);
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
// guest 0x70747c
{
Step s(m,0x70747c,1);
return s.ret(0);
}
L70747d:
// guest 0x70747d
{
Step s(m,0x70747d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x707480
{
Step s(m,0x707480,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x707484
{
Step s(m,0x707484,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707485
{
Step s(m,0x707485,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707486
{
Step s(m,0x707486,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707487
{
Step s(m,0x707487,5);
return s.call(0x707430,0x7355a0,0x70748c);
}
L70748c:
// guest 0x70748c
{
Step s(m,0x70748c,3);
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
// guest 0x70748f
{
Step s(m,0x70748f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707491
{
Step s(m,0x707491,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7074b2;
}
// guest 0x707493
{
Step s(m,0x707493,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x40u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x707496
{
Step s(m,0x707496,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70749a
{
Step s(m,0x70749a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70749b
{
Step s(m,0x70749b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70749c
{
Step s(m,0x70749c,5);
s.put(4,4,0xa163b8u);
s.retire();
}
// guest 0x7074a1
{
Step s(m,0x7074a1,5);
s.put(8,4,0x2u);
s.retire();
}
// guest 0x7074a6
{
Step s(m,0x7074a6,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7074a8
{
Step s(m,0x7074a8,5);
return s.call(0x707430,0x7073e0,0x7074ad);
}
L7074ad:
// guest 0x7074ad
{
Step s(m,0x7074ad,3);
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
// guest 0x7074b0
{
Step s(m,0x7074b0,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
L7074b2:
// guest 0x7074b2
{
Step s(m,0x7074b2,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7074b6
{
Step s(m,0x7074b6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7074ba
{
Step s(m,0x7074ba,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7074be
{
Step s(m,0x7074be,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(12,4),4,t0);
s.retire();
}
// guest 0x7074c0
{
Step s(m,0x7074c0,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
L7074c2:
// guest 0x7074c2
{
Step s(m,0x7074c2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7074c5
{
Step s(m,0x7074c5,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7074c9
{
Step s(m,0x7074c9,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7074cb
{
Step s(m,0x7074cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7074cc
{
Step s(m,0x7074cc,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x7074ce
{
Step s(m,0x7074ce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7074cf
{
Step s(m,0x7074cf,3);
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
// guest 0x7074d2
{
Step s(m,0x7074d2,1);
return s.ret(0);
}
}
Transfer fn_707640(Machine& m,u32 pc){
switch(pc){
case 0x707640:goto L707640;
case 0x70764b:goto L70764b;
case 0x707660:goto L707660;
case 0x707672:goto L707672;
default: throw Fault{Stop::unknown_pc,pc};
}
L707640:
// guest 0x707640
{
Step s(m,0x707640,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707641
{
Step s(m,0x707641,5);
[[maybe_unused]] const Word t0=0x8ac530u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707646
{
Step s(m,0x707646,5);
return s.call(0x707640,0x715dd0,0x70764b);
}
L70764b:
// guest 0x70764b
{
Step s(m,0x70764b,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x70764d
{
Step s(m,0x70764d,3);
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
// guest 0x707650
{
Step s(m,0x707650,2);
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
// guest 0x707652
{
Step s(m,0x707652,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707658;
}
L707654:
// guest 0x707654
{
Step s(m,0x707654,2);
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
// guest 0x707656
{
Step s(m,0x707656,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707657
{
Step s(m,0x707657,1);
return s.ret(0);
}
L707658:
// guest 0x707658
{
Step s(m,0x707658,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70765a
{
Step s(m,0x70765a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70765b
{
Step s(m,0x70765b,5);
return s.call(0x707640,0x731a20,0x707660);
}
L707660:
// guest 0x707660
{
Step s(m,0x707660,3);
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
// guest 0x707663
{
Step s(m,0x707663,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707665
{
Step s(m,0x707665,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707654;
}
// guest 0x707667
{
Step s(m,0x707667,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707668
{
Step s(m,0x707668,5);
[[maybe_unused]] const Word t0=0x8a6de8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70766d
{
Step s(m,0x70766d,5);
return s.call(0x707640,0x731d30,0x707672);
}
L707672:
// guest 0x707672
{
Step s(m,0x707672,3);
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
// guest 0x707675
{
Step s(m,0x707675,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707676
{
Step s(m,0x707676,1);
return s.ret(0);
}
}
Transfer fn_7077c0(Machine& m,u32 pc){
switch(pc){
case 0x7077c0:goto L7077c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7077c0:
// guest 0x7077c0
{
Step s(m,0x7077c0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7077c4
{
Step s(m,0x7077c4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7077c7
{
Step s(m,0x7077c7,5);
s.set_flag(512,less(s.reg(0,4),0xa1ed20u,32));
s.set_flag(516,((s.reg(0,4)^0xa1ed20u^(s.reg(0,4)-0xa1ed20u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1ed20u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1ed20u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7077cc
{
Step s(m,0x7077cc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7077d4;
}
L7077ce:
// guest 0x7077ce
{
Step s(m,0x7077ce,5);
s.put(0,4,0x8ce83cu);
s.retire();
}
// guest 0x7077d3
{
Step s(m,0x7077d3,1);
return s.ret(0);
}
L7077d4:
// guest 0x7077d4
{
Step s(m,0x7077d4,5);
s.set_flag(512,less(s.reg(0,4),0xa249b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa249b8u^(s.reg(0,4)-0xa249b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa249b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa249b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7077d9
{
Step s(m,0x7077d9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7077ce;
}
// guest 0x7077db
{
Step s(m,0x7077db,5);
s.set_flag(512,less(s.reg(0,4),0xa1c698u,32));
s.set_flag(516,((s.reg(0,4)^0xa1c698u^(s.reg(0,4)-0xa1c698u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1c698u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1c698u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7077e0
{
Step s(m,0x7077e0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7077ce;
}
// guest 0x7077e2
{
Step s(m,0x7077e2,5);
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
// guest 0x7077e7
{
Step s(m,0x7077e7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7077ef;
}
// guest 0x7077e9
{
Step s(m,0x7077e9,5);
s.put(0,4,0x8d7968u);
s.retire();
}
// guest 0x7077ee
{
Step s(m,0x7077ee,1);
return s.ret(0);
}
L7077ef:
// guest 0x7077ef
{
Step s(m,0x7077ef,5);
s.set_flag(512,less(s.reg(0,4),0xa1eb98u,32));
s.set_flag(516,((s.reg(0,4)^0xa1eb98u^(s.reg(0,4)-0xa1eb98u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1eb98u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1eb98u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7077f4
{
Step s(m,0x7077f4,5);
s.put(0,4,0x8d795cu);
s.retire();
}
// guest 0x7077f9
{
Step s(m,0x7077f9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707800;
}
// guest 0x7077fb
{
Step s(m,0x7077fb,5);
s.put(0,4,0x8d7954u);
s.retire();
}
L707800:
// guest 0x707800
{
Step s(m,0x707800,1);
return s.ret(0);
}
}
Transfer fn_707810(Machine& m,u32 pc){
switch(pc){
case 0x707810:goto L707810;
case 0x70782f:goto L70782f;
case 0x70783e:goto L70783e;
default: throw Fault{Stop::unknown_pc,pc};
}
L707810:
// guest 0x707810
{
Step s(m,0x707810,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x4u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707815
{
Step s(m,0x707815,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x70781b
{
Step s(m,0x70781b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70781c
{
Step s(m,0x70781c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70781f
{
Step s(m,0x70781f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x707821
{
Step s(m,0x707821,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707822
{
Step s(m,0x707822,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707833;
}
// guest 0x707824
{
Step s(m,0x707824,5);
[[maybe_unused]] const Word t0=0x8d79a8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707829
{
Step s(m,0x707829,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70782a
{
Step s(m,0x70782a,5);
return s.call(0x707810,0x6e15d0,0x70782f);
}
L70782f:
// guest 0x70782f
{
Step s(m,0x70782f,3);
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
// guest 0x707832
{
Step s(m,0x707832,1);
return s.ret(0);
}
L707833:
// guest 0x707833
{
Step s(m,0x707833,5);
[[maybe_unused]] const Word t0=0x8d7978u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707838
{
Step s(m,0x707838,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707839
{
Step s(m,0x707839,5);
return s.call(0x707810,0x6e15d0,0x70783e);
}
L70783e:
// guest 0x70783e
{
Step s(m,0x70783e,3);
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
// guest 0x707841
{
Step s(m,0x707841,1);
return s.ret(0);
}
}
Transfer fn_707a80(Machine& m,u32 pc){
switch(pc){
case 0x707a80:goto L707a80;
case 0x707a91:goto L707a91;
default: throw Fault{Stop::unknown_pc,pc};
}
L707a80:
// guest 0x707a80
{
Step s(m,0x707a80,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707a81
{
Step s(m,0x707a81,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x707a85
{
Step s(m,0x707a85,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707a86
{
Step s(m,0x707a86,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x707a88
{
Step s(m,0x707a88,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x707a8b
{
Step s(m,0x707a8b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707a8c
{
Step s(m,0x707a8c,5);
return s.call(0x707a80,0x6dfd20,0x707a91);
}
L707a91:
// guest 0x707a91
{
Step s(m,0x707a91,3);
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
// guest 0x707a94
{
Step s(m,0x707a94,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707a96
{
Step s(m,0x707a96,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707a9b;
}
// guest 0x707a98
{
Step s(m,0x707a98,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707a99
{
Step s(m,0x707a99,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x707a9a
{
Step s(m,0x707a9a,1);
return s.ret(0);
}
L707a9b:
// guest 0x707a9b
{
Step s(m,0x707a9b,2);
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
// guest 0x707a9d
{
Step s(m,0x707a9d,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L707ac3;
}
// guest 0x707a9f
{
Step s(m,0x707a9f,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x707aa3
{
Step s(m,0x707aa3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707aa4
{
Step s(m,0x707aa4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(12,4,t2);
s.retire();
}
// guest 0x707aa8
{
Step s(m,0x707aa8,3);
s.set_flag(512,carry(s.reg(8,4),0xcu,32));
s.set_flag(516,((s.reg(8,4)^0xcu^(s.reg(8,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0xcu,32));
s.put(8,4,add(s.reg(8,4),0xcu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x707aab
{
Step s(m,0x707aab,2);
s.retire();
goto L707ab0;
}
L707ab0:
// guest 0x707ab0
{
Step s(m,0x707ab0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x707ab2
{
Step s(m,0x707ab2,3);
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
// guest 0x707ab5
{
Step s(m,0x707ab5,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(12,4),4,t0);
s.retire();
}
// guest 0x707ab7
{
Step s(m,0x707ab7,3);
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
// guest 0x707aba
{
Step s(m,0x707aba,3);
s.set_flag(512,carry(s.reg(12,4),0x4u,32));
s.set_flag(516,((s.reg(12,4)^0x4u^(s.reg(12,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),0x4u,32));
s.put(12,4,add(s.reg(12,4),0x4u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x707abd
{
Step s(m,0x707abd,3);
s.set_flag(512,less(s.reg(20,4),0x1u,32));
s.set_flag(516,((s.reg(20,4)^0x1u^(s.reg(20,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),0x1u,32));
s.put(20,4,sub(s.reg(20,4),0x1u,32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x707ac0
{
Step s(m,0x707ac0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707ab0;
}
// guest 0x707ac2
{
Step s(m,0x707ac2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L707ac3:
// guest 0x707ac3
{
Step s(m,0x707ac3,3);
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
// guest 0x707ac6
{
Step s(m,0x707ac6,2);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L707ae3;
}
// guest 0x707ac8
{
Step s(m,0x707ac8,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x707acc
{
Step s(m,0x707acc,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L707ad0:
// guest 0x707ad0
{
Step s(m,0x707ad0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0xfffffffcu,32));
s.set_flag(516,((t0^0xfffffffcu^(t0+0xfffffffcu))>>4)&1);
s.set_flag(523,scarry(t0,0xfffffffcu,32));
[[maybe_unused]] const Word t3=add(t0,0xfffffffcu,32);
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
// guest 0x707ad3
{
Step s(m,0x707ad3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x707ad5
{
Step s(m,0x707ad5,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x707ad7
{
Step s(m,0x707ad7,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x707ad9
{
Step s(m,0x707ad9,3);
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
// guest 0x707adc
{
Step s(m,0x707adc,3);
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
// guest 0x707adf
{
Step s(m,0x707adf,2);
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
// guest 0x707ae1
{
Step s(m,0x707ae1,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L707ad0;
}
L707ae3:
// guest 0x707ae3
{
Step s(m,0x707ae3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707ae4
{
Step s(m,0x707ae4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x707ae5
{
Step s(m,0x707ae5,1);
return s.ret(0);
}
}
Transfer fn_707af0(Machine& m,u32 pc){
switch(pc){
case 0x707af0:goto L707af0;
case 0x707af9:goto L707af9;
default: throw Fault{Stop::unknown_pc,pc};
}
L707af0:
// guest 0x707af0
{
Step s(m,0x707af0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707af1
{
Step s(m,0x707af1,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x707af3
{
Step s(m,0x707af3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707af4
{
Step s(m,0x707af4,5);
return s.call(0x707af0,0x6dfd20,0x707af9);
}
L707af9:
// guest 0x707af9
{
Step s(m,0x707af9,3);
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
// guest 0x707afc
{
Step s(m,0x707afc,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707afe
{
Step s(m,0x707afe,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707b02;
}
// guest 0x707b00
{
Step s(m,0x707b00,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x707b01
{
Step s(m,0x707b01,1);
return s.ret(0);
}
L707b02:
// guest 0x707b02
{
Step s(m,0x707b02,3);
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
// guest 0x707b05
{
Step s(m,0x707b05,2);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L707b23;
}
// guest 0x707b07
{
Step s(m,0x707b07,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x707b0b
{
Step s(m,0x707b0b,2);
s.retire();
goto L707b10;
}
L707b10:
// guest 0x707b10
{
Step s(m,0x707b10,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0xfffffffcu,32));
s.set_flag(516,((t0^0xfffffffcu^(t0+0xfffffffcu))>>4)&1);
s.set_flag(523,scarry(t0,0xfffffffcu,32));
[[maybe_unused]] const Word t3=add(t0,0xfffffffcu,32);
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
// guest 0x707b13
{
Step s(m,0x707b13,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x707b15
{
Step s(m,0x707b15,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x707b17
{
Step s(m,0x707b17,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x707b19
{
Step s(m,0x707b19,3);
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
// guest 0x707b1c
{
Step s(m,0x707b1c,3);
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
// guest 0x707b1f
{
Step s(m,0x707b1f,2);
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
// guest 0x707b21
{
Step s(m,0x707b21,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L707b10;
}
L707b23:
// guest 0x707b23
{
Step s(m,0x707b23,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x707b24
{
Step s(m,0x707b24,1);
return s.ret(0);
}
}
Transfer fn_707d70(Machine& m,u32 pc){
switch(pc){
case 0x707d70:goto L707d70;
case 0x707d8e:goto L707d8e;
case 0x707db9:goto L707db9;
case 0x707dc8:goto L707dc8;
case 0x707de0:goto L707de0;
default: throw Fault{Stop::unknown_pc,pc};
}
L707d70:
// guest 0x707d70
{
Step s(m,0x707d70,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707d71
{
Step s(m,0x707d71,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x707d75
{
Step s(m,0x707d75,2);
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
// guest 0x707d77
{
Step s(m,0x707d77,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707df0;
}
// guest 0x707d79
{
Step s(m,0x707d79,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x707d7c
{
Step s(m,0x707d7c,5);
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
// guest 0x707d81
{
Step s(m,0x707d81,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707de7;
}
// guest 0x707d83
{
Step s(m,0x707d83,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707d88
{
Step s(m,0x707d88,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707d89
{
Step s(m,0x707d89,5);
return s.call(0x707d70,0x6d5670,0x707d8e);
}
L707d8e:
// guest 0x707d8e
{
Step s(m,0x707d8e,3);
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
// guest 0x707d91
{
Step s(m,0x707d91,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707d93
{
Step s(m,0x707d93,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707de7;
}
// guest 0x707d95
{
Step s(m,0x707d95,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x707d98
{
Step s(m,0x707d98,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x707d9b
{
Step s(m,0x707d9b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707d9d
{
Step s(m,0x707d9d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707dd0;
}
// guest 0x707d9f
{
Step s(m,0x707d9f,7);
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
// guest 0x707da6
{
Step s(m,0x707da6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707dd0;
}
// guest 0x707da8
{
Step s(m,0x707da8,7);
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
// guest 0x707daf
{
Step s(m,0x707daf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707dd0;
}
// guest 0x707db1
{
Step s(m,0x707db1,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707db3
{
Step s(m,0x707db3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707db4
{
Step s(m,0x707db4,5);
return s.call(0x707d70,0x702c30,0x707db9);
}
L707db9:
// guest 0x707db9
{
Step s(m,0x707db9,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x707dbb
{
Step s(m,0x707dbb,3);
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
// guest 0x707dbe
{
Step s(m,0x707dbe,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x707dc1
{
Step s(m,0x707dc1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L707dea;
}
// guest 0x707dc3
{
Step s(m,0x707dc3,5);
return s.call(0x707d70,0x6e0fc0,0x707dc8);
}
L707dc8:
// guest 0x707dc8
{
Step s(m,0x707dc8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x707dca
{
Step s(m,0x707dca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L707dea;
}
// guest 0x707dcc
{
Step s(m,0x707dcc,2);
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
// guest 0x707dce
{
Step s(m,0x707dce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707dcf
{
Step s(m,0x707dcf,1);
return s.ret(0);
}
L707dd0:
// guest 0x707dd0
{
Step s(m,0x707dd0,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x707dd5
{
Step s(m,0x707dd5,5);
[[maybe_unused]] const Word t0=0x8d7a68u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707dda
{
Step s(m,0x707dda,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x707ddb
{
Step s(m,0x707ddb,5);
return s.call(0x707d70,0x6e0f80,0x707de0);
}
L707de0:
// guest 0x707de0
{
Step s(m,0x707de0,3);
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
// guest 0x707de3
{
Step s(m,0x707de3,2);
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
// guest 0x707de5
{
Step s(m,0x707de5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707de6
{
Step s(m,0x707de6,1);
return s.ret(0);
}
L707de7:
// guest 0x707de7
{
Step s(m,0x707de7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L707dea:
// guest 0x707dea
{
Step s(m,0x707dea,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x707dee
{
Step s(m,0x707dee,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
L707df0:
// guest 0x707df0
{
Step s(m,0x707df0,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x707df5
{
Step s(m,0x707df5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x707df6
{
Step s(m,0x707df6,1);
return s.ret(0);
}
}
Transfer fn_7081c0(Machine& m,u32 pc){
switch(pc){
case 0x7081c0:goto L7081c0;
case 0x7081c8:goto L7081c8;
case 0x7081dd:goto L7081dd;
case 0x7081ea:goto L7081ea;
case 0x7081fc:goto L7081fc;
default: throw Fault{Stop::unknown_pc,pc};
}
L7081c0:
// guest 0x7081c0
{
Step s(m,0x7081c0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081c1
{
Step s(m,0x7081c1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081c2
{
Step s(m,0x7081c2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081c3
{
Step s(m,0x7081c3,5);
return s.call(0x7081c0,0x6de330,0x7081c8);
}
L7081c8:
// guest 0x7081c8
{
Step s(m,0x7081c8,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7081ca
{
Step s(m,0x7081ca,3);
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
// guest 0x7081cd
{
Step s(m,0x7081cd,2);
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
// guest 0x7081cf
{
Step s(m,0x7081cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L708201;
}
// guest 0x7081d1
{
Step s(m,0x7081d1,6);
s.put(4,4,s.load(0xa178f0u,4));
s.retire();
}
// guest 0x7081d7
{
Step s(m,0x7081d7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081d8
{
Step s(m,0x7081d8,5);
return s.call(0x7081c0,0x6e1110,0x7081dd);
}
L7081dd:
// guest 0x7081dd
{
Step s(m,0x7081dd,3);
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
// guest 0x7081e0
{
Step s(m,0x7081e0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7081e2
{
Step s(m,0x7081e2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7081ff;
}
// guest 0x7081e4
{
Step s(m,0x7081e4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081e5
{
Step s(m,0x7081e5,5);
return s.call(0x7081c0,0x6ecc50,0x7081ea);
}
L7081ea:
// guest 0x7081ea
{
Step s(m,0x7081ea,6);
s.put(8,4,s.load(0xa16f8cu,4));
s.retire();
}
// guest 0x7081f0
{
Step s(m,0x7081f0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081f1
{
Step s(m,0x7081f1,5);
[[maybe_unused]] const Word t0=0x8d7aacu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081f6
{
Step s(m,0x7081f6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7081f7
{
Step s(m,0x7081f7,5);
return s.call(0x7081c0,0x6e15d0,0x7081fc);
}
L7081fc:
// guest 0x7081fc
{
Step s(m,0x7081fc,3);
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
L7081ff:
// guest 0x7081ff
{
Step s(m,0x7081ff,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
L708201:
// guest 0x708201
{
Step s(m,0x708201,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x708202
{
Step s(m,0x708202,1);
return s.ret(0);
}
}
Transfer fn_7083e0(Machine& m,u32 pc){
switch(pc){
case 0x7083e0:goto L7083e0;
case 0x7083ea:goto L7083ea;
case 0x708401:goto L708401;
default: throw Fault{Stop::unknown_pc,pc};
}
L7083e0:
// guest 0x7083e0
{
Step s(m,0x7083e0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7083e2
{
Step s(m,0x7083e2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L708404;
}
// guest 0x7083e4
{
Step s(m,0x7083e4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7083e5
{
Step s(m,0x7083e5,5);
return s.call(0x7083e0,0x6ecc50,0x7083ea);
}
L7083ea:
// guest 0x7083ea
{
Step s(m,0x7083ea,3);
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
// guest 0x7083ed
{
Step s(m,0x7083ed,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7083ef
{
Step s(m,0x7083ef,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L708404;
}
// guest 0x7083f1
{
Step s(m,0x7083f1,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7083f5
{
Step s(m,0x7083f5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7083f6
{
Step s(m,0x7083f6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7083fa
{
Step s(m,0x7083fa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7083fb
{
Step s(m,0x7083fb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7083fc
{
Step s(m,0x7083fc,5);
return s.call(0x7083e0,0x6e15d0,0x708401);
}
L708401:
// guest 0x708401
{
Step s(m,0x708401,3);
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
L708404:
// guest 0x708404
{
Step s(m,0x708404,1);
return s.ret(0);
}
}
Transfer fn_70bc90(Machine& m,u32 pc){
switch(pc){
case 0x70bc90:goto L70bc90;
case 0x70bcb2:goto L70bcb2;
default: throw Fault{Stop::unknown_pc,pc};
}
L70bc90:
// guest 0x70bc90
{
Step s(m,0x70bc90,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70bc94
{
Step s(m,0x70bc94,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70bc98
{
Step s(m,0x70bc98,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70bc9c
{
Step s(m,0x70bc9c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bc9e
{
Step s(m,0x70bc9e,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bca0
{
Step s(m,0x70bca0,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bca2
{
Step s(m,0x70bca2,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bca4
{
Step s(m,0x70bca4,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bca6
{
Step s(m,0x70bca6,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bca8
{
Step s(m,0x70bca8,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bcaa
{
Step s(m,0x70bcaa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bcab
{
Step s(m,0x70bcab,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bcac
{
Step s(m,0x70bcac,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70bcad
{
Step s(m,0x70bcad,5);
return s.call(0x70bc90,0x70b600,0x70bcb2);
}
L70bcb2:
// guest 0x70bcb2
{
Step s(m,0x70bcb2,3);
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
// guest 0x70bcb5
{
Step s(m,0x70bcb5,1);
return s.ret(0);
}
}
Transfer fn_70c070(Machine& m,u32 pc){
switch(pc){
case 0x70c070:goto L70c070;
case 0x70c075:goto L70c075;
case 0x70c07b:goto L70c07b;
case 0x70c095:goto L70c095;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c070:
// guest 0x70c070
{
Step s(m,0x70c070,5);
return s.call(0x70c070,0x751210,0x70c075);
}
L70c075:
// guest 0x70c075
{
Step s(m,0x70c075,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c076
{
Step s(m,0x70c076,5);
return s.call(0x70c070,0x7511b0,0x70c07b);
}
L70c07b:
// guest 0x70c07b
{
Step s(m,0x70c07b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c07c
{
Step s(m,0x70c07c,5);
[[maybe_unused]] const Word t0=0x8d7fb4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c081
{
Step s(m,0x70c081,5);
[[maybe_unused]] const Word t0=0x8d7fa0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c086
{
Step s(m,0x70c086,5);
[[maybe_unused]] const Word t0=0xfau;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c08b
{
Step s(m,0x70c08b,5);
[[maybe_unused]] const Word t0=0xa6d280u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c090
{
Step s(m,0x70c090,5);
return s.call(0x70c070,0x724fe0,0x70c095);
}
L70c095:
// guest 0x70c095
{
Step s(m,0x70c095,3);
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
// guest 0x70c098
{
Step s(m,0x70c098,5);
s.put(0,4,0xa6d280u);
s.retire();
}
// guest 0x70c09d
{
Step s(m,0x70c09d,1);
return s.ret(0);
}
}
Transfer fn_70c0a0(Machine& m,u32 pc){
switch(pc){
case 0x70c0a0:goto L70c0a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c0a0:
// guest 0x70c0a0
{
Step s(m,0x70c0a0,5);
s.put(0,4,0x8d7fbcu);
s.retire();
}
// guest 0x70c0a5
{
Step s(m,0x70c0a5,1);
return s.ret(0);
}
}
Transfer fn_70c1a0(Machine& m,u32 pc){
switch(pc){
case 0x70c1a0:goto L70c1a0;
case 0x70c1b4:goto L70c1b4;
case 0x70c1cf:goto L70c1cf;
case 0x70c1ec:goto L70c1ec;
case 0x70c1f5:goto L70c1f5;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c1a0:
// guest 0x70c1a0
{
Step s(m,0x70c1a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1a1
{
Step s(m,0x70c1a1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70c1a5
{
Step s(m,0x70c1a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1a6
{
Step s(m,0x70c1a6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70c1aa
{
Step s(m,0x70c1aa,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c1ad
{
Step s(m,0x70c1ad,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1ae
{
Step s(m,0x70c1ae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1af
{
Step s(m,0x70c1af,5);
return s.call(0x70c1a0,0x6fbcc0,0x70c1b4);
}
L70c1b4:
// guest 0x70c1b4
{
Step s(m,0x70c1b4,3);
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
// guest 0x70c1b7
{
Step s(m,0x70c1b7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c1b9
{
Step s(m,0x70c1b9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c1c4;
}
// guest 0x70c1bb
{
Step s(m,0x70c1bb,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70c1bf
{
Step s(m,0x70c1bf,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x70c1c1
{
Step s(m,0x70c1c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c1c2
{
Step s(m,0x70c1c2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c1c3
{
Step s(m,0x70c1c3,1);
return s.ret(0);
}
L70c1c4:
// guest 0x70c1c4
{
Step s(m,0x70c1c4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c1c7
{
Step s(m,0x70c1c7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1c8
{
Step s(m,0x70c1c8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1c9
{
Step s(m,0x70c1c9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1ca
{
Step s(m,0x70c1ca,5);
return s.call(0x70c1a0,0x6dfe20,0x70c1cf);
}
L70c1cf:
// guest 0x70c1cf
{
Step s(m,0x70c1cf,3);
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
// guest 0x70c1d2
{
Step s(m,0x70c1d2,2);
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
// guest 0x70c1d4
{
Step s(m,0x70c1d4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c1d6
{
Step s(m,0x70c1d6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70c1da
{
Step s(m,0x70c1da,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L70c205;
}
// guest 0x70c1dc
{
Step s(m,0x70c1dc,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
L70c1e0:
// guest 0x70c1e0
{
Step s(m,0x70c1e0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c1e3
{
Step s(m,0x70c1e3,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1e4
{
Step s(m,0x70c1e4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1e5
{
Step s(m,0x70c1e5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1e6
{
Step s(m,0x70c1e6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1e7
{
Step s(m,0x70c1e7,5);
return s.call(0x70c1a0,0x6dfe60,0x70c1ec);
}
L70c1ec:
// guest 0x70c1ec
{
Step s(m,0x70c1ec,3);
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
// guest 0x70c1ef
{
Step s(m,0x70c1ef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c1f0
{
Step s(m,0x70c1f0,5);
return s.call(0x70c1a0,0x70c1a0,0x70c1f5);
}
L70c1f5:
// guest 0x70c1f5
{
Step s(m,0x70c1f5,3);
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
// guest 0x70c1f8
{
Step s(m,0x70c1f8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c1fa
{
Step s(m,0x70c1fa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c207;
}
// guest 0x70c1fc
{
Step s(m,0x70c1fc,3);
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
// guest 0x70c1ff
{
Step s(m,0x70c1ff,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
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
// guest 0x70c203
{
Step s(m,0x70c203,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c1e0;
}
L70c205:
// guest 0x70c205
{
Step s(m,0x70c205,2);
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
L70c207:
// guest 0x70c207
{
Step s(m,0x70c207,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c208
{
Step s(m,0x70c208,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c209
{
Step s(m,0x70c209,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c20a
{
Step s(m,0x70c20a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c20b
{
Step s(m,0x70c20b,1);
return s.ret(0);
}
}
Transfer fn_70c4e0(Machine& m,u32 pc){
switch(pc){
case 0x70c4e0:goto L70c4e0;
case 0x70c4f5:goto L70c4f5;
case 0x70c516:goto L70c516;
case 0x70c526:goto L70c526;
case 0x70c54b:goto L70c54b;
case 0x70c55a:goto L70c55a;
case 0x70c568:goto L70c568;
case 0x70c57b:goto L70c57b;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c4e0:
// guest 0x70c4e0
{
Step s(m,0x70c4e0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c4e1
{
Step s(m,0x70c4e1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c4e2
{
Step s(m,0x70c4e2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x70c4e6
{
Step s(m,0x70c4e6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c4e9
{
Step s(m,0x70c4e9,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c4ea
{
Step s(m,0x70c4ea,5);
[[maybe_unused]] const Word t0=0x8c8598u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c4ef
{
Step s(m,0x70c4ef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c4f0
{
Step s(m,0x70c4f0,5);
return s.call(0x70c4e0,0x6fd8b0,0x70c4f5);
}
L70c4f5:
// guest 0x70c4f5
{
Step s(m,0x70c4f5,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x70c4f7
{
Step s(m,0x70c4f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c4fa
{
Step s(m,0x70c4fa,3);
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
// guest 0x70c4fd
{
Step s(m,0x70c4fd,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c4ff
{
Step s(m,0x70c4ff,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c52d;
}
// guest 0x70c501
{
Step s(m,0x70c501,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c504
{
Step s(m,0x70c504,5);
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
// guest 0x70c509
{
Step s(m,0x70c509,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c51d;
}
// guest 0x70c50b
{
Step s(m,0x70c50b,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c510
{
Step s(m,0x70c510,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c511
{
Step s(m,0x70c511,5);
return s.call(0x70c4e0,0x6d5670,0x70c516);
}
L70c516:
// guest 0x70c516
{
Step s(m,0x70c516,3);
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
// guest 0x70c519
{
Step s(m,0x70c519,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c51b
{
Step s(m,0x70c51b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c52d;
}
L70c51d:
// guest 0x70c51d
{
Step s(m,0x70c51d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70c520
{
Step s(m,0x70c520,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c521
{
Step s(m,0x70c521,5);
return s.call(0x70c4e0,0x6ecc50,0x70c526);
}
L70c526:
// guest 0x70c526
{
Step s(m,0x70c526,3);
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
// guest 0x70c529
{
Step s(m,0x70c529,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x70c52b
{
Step s(m,0x70c52b,2);
s.retire();
goto L70c532;
}
L70c52d:
// guest 0x70c52d
{
Step s(m,0x70c52d,5);
s.put(12,4,0x8d0e38u);
s.retire();
}
L70c532:
// guest 0x70c532
{
Step s(m,0x70c532,2);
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
// guest 0x70c534
{
Step s(m,0x70c534,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c56f;
}
// guest 0x70c536
{
Step s(m,0x70c536,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c539
{
Step s(m,0x70c539,5);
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
// guest 0x70c53e
{
Step s(m,0x70c53e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c552;
}
// guest 0x70c540
{
Step s(m,0x70c540,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c545
{
Step s(m,0x70c545,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c546
{
Step s(m,0x70c546,5);
return s.call(0x70c4e0,0x6d5670,0x70c54b);
}
L70c54b:
// guest 0x70c54b
{
Step s(m,0x70c54b,3);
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
// guest 0x70c54e
{
Step s(m,0x70c54e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c550
{
Step s(m,0x70c550,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c56f;
}
L70c552:
// guest 0x70c552
{
Step s(m,0x70c552,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c553
{
Step s(m,0x70c553,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c554
{
Step s(m,0x70c554,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c555
{
Step s(m,0x70c555,5);
return s.call(0x70c4e0,0x6ecc50,0x70c55a);
}
L70c55a:
// guest 0x70c55a
{
Step s(m,0x70c55a,3);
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
// guest 0x70c55d
{
Step s(m,0x70c55d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c55e
{
Step s(m,0x70c55e,5);
[[maybe_unused]] const Word t0=0x8d8178u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c563
{
Step s(m,0x70c563,5);
return s.call(0x70c4e0,0x6f2070,0x70c568);
}
L70c568:
// guest 0x70c568
{
Step s(m,0x70c568,3);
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
// guest 0x70c56b
{
Step s(m,0x70c56b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c56c
{
Step s(m,0x70c56c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c56d
{
Step s(m,0x70c56d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c56e
{
Step s(m,0x70c56e,1);
return s.ret(0);
}
L70c56f:
// guest 0x70c56f
{
Step s(m,0x70c56f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c570
{
Step s(m,0x70c570,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c571
{
Step s(m,0x70c571,5);
[[maybe_unused]] const Word t0=0x8d8164u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c576
{
Step s(m,0x70c576,5);
return s.call(0x70c4e0,0x6f2070,0x70c57b);
}
L70c57b:
// guest 0x70c57b
{
Step s(m,0x70c57b,3);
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
// guest 0x70c57e
{
Step s(m,0x70c57e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c57f
{
Step s(m,0x70c57f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c580
{
Step s(m,0x70c580,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c581
{
Step s(m,0x70c581,1);
return s.ret(0);
}
}
Transfer fn_70c700(Machine& m,u32 pc){
switch(pc){
case 0x70c700:goto L70c700;
case 0x70c72c:goto L70c72c;
case 0x70c749:goto L70c749;
case 0x70c763:goto L70c763;
case 0x70c76c:goto L70c76c;
case 0x70c7a3:goto L70c7a3;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c700:
// guest 0x70c700
{
Step s(m,0x70c700,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c701
{
Step s(m,0x70c701,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x70c705
{
Step s(m,0x70c705,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c706
{
Step s(m,0x70c706,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x70c70a
{
Step s(m,0x70c70a,2);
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
// guest 0x70c70c
{
Step s(m,0x70c70c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c716;
}
// guest 0x70c70e
{
Step s(m,0x70c70e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c70f
{
Step s(m,0x70c70f,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x70c714
{
Step s(m,0x70c714,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c715
{
Step s(m,0x70c715,1);
return s.ret(0);
}
L70c716:
// guest 0x70c716
{
Step s(m,0x70c716,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c719
{
Step s(m,0x70c719,5);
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
// guest 0x70c71e
{
Step s(m,0x70c71e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c71f
{
Step s(m,0x70c71f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c789;
}
// guest 0x70c721
{
Step s(m,0x70c721,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c726
{
Step s(m,0x70c726,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c727
{
Step s(m,0x70c727,5);
return s.call(0x70c700,0x6d5670,0x70c72c);
}
L70c72c:
// guest 0x70c72c
{
Step s(m,0x70c72c,3);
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
// guest 0x70c72f
{
Step s(m,0x70c72f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c731
{
Step s(m,0x70c731,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c789;
}
// guest 0x70c733
{
Step s(m,0x70c733,2);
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
// guest 0x70c735
{
Step s(m,0x70c735,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c77a;
}
// guest 0x70c737
{
Step s(m,0x70c737,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x70c73e
{
Step s(m,0x70c73e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c77a;
}
// guest 0x70c740
{
Step s(m,0x70c740,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c743
{
Step s(m,0x70c743,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c744
{
Step s(m,0x70c744,5);
return s.call(0x70c700,0x6dfe20,0x70c749);
}
L70c749:
// guest 0x70c749
{
Step s(m,0x70c749,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x70c74b
{
Step s(m,0x70c74b,3);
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
// guest 0x70c74e
{
Step s(m,0x70c74e,2);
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
// guest 0x70c750
{
Step s(m,0x70c750,2);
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
// guest 0x70c752
{
Step s(m,0x70c752,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L70c77a;
}
L70c754:
// guest 0x70c754
{
Step s(m,0x70c754,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70c758
{
Step s(m,0x70c758,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c75b
{
Step s(m,0x70c75b,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c75c
{
Step s(m,0x70c75c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c75d
{
Step s(m,0x70c75d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c75e
{
Step s(m,0x70c75e,5);
return s.call(0x70c700,0x6dfe60,0x70c763);
}
L70c763:
// guest 0x70c763
{
Step s(m,0x70c763,3);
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
// guest 0x70c766
{
Step s(m,0x70c766,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c767
{
Step s(m,0x70c767,5);
return s.call(0x70c700,0x70c700,0x70c76c);
}
L70c76c:
// guest 0x70c76c
{
Step s(m,0x70c76c,3);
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
// guest 0x70c76f
{
Step s(m,0x70c76f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c771
{
Step s(m,0x70c771,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c780;
}
// guest 0x70c773
{
Step s(m,0x70c773,3);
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
// guest 0x70c776
{
Step s(m,0x70c776,2);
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
// guest 0x70c778
{
Step s(m,0x70c778,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c754;
}
L70c77a:
// guest 0x70c77a
{
Step s(m,0x70c77a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c77b
{
Step s(m,0x70c77b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c77c
{
Step s(m,0x70c77c,2);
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
// guest 0x70c77e
{
Step s(m,0x70c77e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c77f
{
Step s(m,0x70c77f,1);
return s.ret(0);
}
L70c780:
// guest 0x70c780
{
Step s(m,0x70c780,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c781
{
Step s(m,0x70c781,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c782
{
Step s(m,0x70c782,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x70c787
{
Step s(m,0x70c787,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c788
{
Step s(m,0x70c788,1);
return s.ret(0);
}
L70c789:
// guest 0x70c789
{
Step s(m,0x70c789,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c78a
{
Step s(m,0x70c78a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70c78d
{
Step s(m,0x70c78d,2);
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
// guest 0x70c78f
{
Step s(m,0x70c78f,2);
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
// guest 0x70c791
{
Step s(m,0x70c791,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L70c7b4;
}
// guest 0x70c793
{
Step s(m,0x70c793,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xcu,32);
s.put(28,4,t0);
s.retire();
}
L70c796:
// guest 0x70c796
{
Step s(m,0x70c796,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x70c798
{
Step s(m,0x70c798,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70c79c
{
Step s(m,0x70c79c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c79d
{
Step s(m,0x70c79d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c79e
{
Step s(m,0x70c79e,5);
return s.call(0x70c700,0x70c700,0x70c7a3);
}
L70c7a3:
// guest 0x70c7a3
{
Step s(m,0x70c7a3,3);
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
// guest 0x70c7a6
{
Step s(m,0x70c7a6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c7a8
{
Step s(m,0x70c7a8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c7bb;
}
// guest 0x70c7aa
{
Step s(m,0x70c7aa,3);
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
// guest 0x70c7ad
{
Step s(m,0x70c7ad,3);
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
// guest 0x70c7b0
{
Step s(m,0x70c7b0,2);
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
// guest 0x70c7b2
{
Step s(m,0x70c7b2,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c796;
}
L70c7b4:
// guest 0x70c7b4
{
Step s(m,0x70c7b4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c7b5
{
Step s(m,0x70c7b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c7b6
{
Step s(m,0x70c7b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c7b7
{
Step s(m,0x70c7b7,2);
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
// guest 0x70c7b9
{
Step s(m,0x70c7b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c7ba
{
Step s(m,0x70c7ba,1);
return s.ret(0);
}
L70c7bb:
// guest 0x70c7bb
{
Step s(m,0x70c7bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70c7bc
{
Step s(m,0x70c7bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70c7bd
{
Step s(m,0x70c7bd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70c7be
{
Step s(m,0x70c7be,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x70c7c3
{
Step s(m,0x70c7c3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x70c7c4
{
Step s(m,0x70c7c4,1);
return s.ret(0);
}
}
Transfer fn_70c8c0(Machine& m,u32 pc){
switch(pc){
case 0x70c8c0:goto L70c8c0;
case 0x70c8e8:goto L70c8e8;
case 0x70c90a:goto L70c90a;
case 0x70c928:goto L70c928;
case 0x70c940:goto L70c940;
case 0x70c957:goto L70c957;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c8c0:
// guest 0x70c8c0
{
Step s(m,0x70c8c0,3);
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
// guest 0x70c8c3
{
Step s(m,0x70c8c3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c8c7
{
Step s(m,0x70c8c7,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x70c8ca
{
Step s(m,0x70c8ca,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c8cb
{
Step s(m,0x70c8cb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x70c8cf
{
Step s(m,0x70c8cf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c8d0
{
Step s(m,0x70c8d0,5);
[[maybe_unused]] const Word t0=0xa1e968u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c8d5
{
Step s(m,0x70c8d5,5);
[[maybe_unused]] const Word t0=0x8d81c0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c8da
{
Step s(m,0x70c8da,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c8db
{
Step s(m,0x70c8db,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xa163b8u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x70c8e3
{
Step s(m,0x70c8e3,5);
return s.call(0x70c8c0,0x6e7c80,0x70c8e8);
}
L70c8e8:
// guest 0x70c8e8
{
Step s(m,0x70c8e8,3);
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
// guest 0x70c8eb
{
Step s(m,0x70c8eb,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c8ed
{
Step s(m,0x70c8ed,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c943;
}
// guest 0x70c8ef
{
Step s(m,0x70c8ef,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x70c8f2
{
Step s(m,0x70c8f2,5);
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
// guest 0x70c8f7
{
Step s(m,0x70c8f7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c911;
}
// guest 0x70c8f9
{
Step s(m,0x70c8f9,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c8fd
{
Step s(m,0x70c8fd,2);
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
// guest 0x70c8ff
{
Step s(m,0x70c8ff,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c900
{
Step s(m,0x70c900,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c901
{
Step s(m,0x70c901,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70c905
{
Step s(m,0x70c905,5);
return s.call(0x70c8c0,0x70c7d0,0x70c90a);
}
L70c90a:
// guest 0x70c90a
{
Step s(m,0x70c90a,3);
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
// guest 0x70c90d
{
Step s(m,0x70c90d,3);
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
// guest 0x70c910
{
Step s(m,0x70c910,1);
return s.ret(0);
}
L70c911:
// guest 0x70c911
{
Step s(m,0x70c911,7);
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
// guest 0x70c918
{
Step s(m,0x70c918,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70c94c;
}
// guest 0x70c91a
{
Step s(m,0x70c91a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c91d
{
Step s(m,0x70c91d,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c922
{
Step s(m,0x70c922,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c923
{
Step s(m,0x70c923,5);
return s.call(0x70c8c0,0x6d5670,0x70c928);
}
L70c928:
// guest 0x70c928
{
Step s(m,0x70c928,3);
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
// guest 0x70c92b
{
Step s(m,0x70c92b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c92d
{
Step s(m,0x70c92d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70c949;
}
// guest 0x70c92f
{
Step s(m,0x70c92f,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x70c935
{
Step s(m,0x70c935,5);
[[maybe_unused]] const Word t0=0x8d818cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c93a
{
Step s(m,0x70c93a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c93b
{
Step s(m,0x70c93b,5);
return s.call(0x70c8c0,0x6e0f80,0x70c940);
}
L70c940:
// guest 0x70c940
{
Step s(m,0x70c940,3);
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
L70c943:
// guest 0x70c943
{
Step s(m,0x70c943,2);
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
// guest 0x70c945
{
Step s(m,0x70c945,3);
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
// guest 0x70c948
{
Step s(m,0x70c948,1);
return s.ret(0);
}
L70c949:
// guest 0x70c949
{
Step s(m,0x70c949,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
L70c94c:
// guest 0x70c94c
{
Step s(m,0x70c94c,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c950
{
Step s(m,0x70c950,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c951
{
Step s(m,0x70c951,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c952
{
Step s(m,0x70c952,5);
return s.call(0x70c8c0,0x70c7d0,0x70c957);
}
L70c957:
// guest 0x70c957
{
Step s(m,0x70c957,3);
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
// guest 0x70c95a
{
Step s(m,0x70c95a,3);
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
// guest 0x70c95d
{
Step s(m,0x70c95d,1);
return s.ret(0);
}
}
Transfer fn_70c9e0(Machine& m,u32 pc){
switch(pc){
case 0x70c9e0:goto L70c9e0;
case 0x70c9f4:goto L70c9f4;
case 0x70ca0a:goto L70ca0a;
default: throw Fault{Stop::unknown_pc,pc};
}
L70c9e0:
// guest 0x70c9e0
{
Step s(m,0x70c9e0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c9e1
{
Step s(m,0x70c9e1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x70c9e5
{
Step s(m,0x70c9e5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c9e6
{
Step s(m,0x70c9e6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70c9ea
{
Step s(m,0x70c9ea,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70c9ed
{
Step s(m,0x70c9ed,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c9ee
{
Step s(m,0x70c9ee,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70c9ef
{
Step s(m,0x70c9ef,5);
return s.call(0x70c9e0,0x6fbcc0,0x70c9f4);
}
L70c9f4:
// guest 0x70c9f4
{
Step s(m,0x70c9f4,3);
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
// guest 0x70c9f7
{
Step s(m,0x70c9f7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70c9f9
{
Step s(m,0x70c9f9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70ca0d;
}
// guest 0x70c9fb
{
Step s(m,0x70c9fb,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70c9fe
{
Step s(m,0x70c9fe,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x70ca02
{
Step s(m,0x70ca02,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca03
{
Step s(m,0x70ca03,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca04
{
Step s(m,0x70ca04,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca05
{
Step s(m,0x70ca05,5);
return s.call(0x70c9e0,0x70c1a0,0x70ca0a);
}
L70ca0a:
// guest 0x70ca0a
{
Step s(m,0x70ca0a,3);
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
L70ca0d:
// guest 0x70ca0d
{
Step s(m,0x70ca0d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70ca0e
{
Step s(m,0x70ca0e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70ca0f
{
Step s(m,0x70ca0f,1);
return s.ret(0);
}
}
Transfer fn_70ca10(Machine& m,u32 pc){
switch(pc){
case 0x70ca10:goto L70ca10;
case 0x70ca22:goto L70ca22;
case 0x70ca49:goto L70ca49;
case 0x70ca5c:goto L70ca5c;
default: throw Fault{Stop::unknown_pc,pc};
}
L70ca10:
// guest 0x70ca10
{
Step s(m,0x70ca10,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70ca12
{
Step s(m,0x70ca12,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca13
{
Step s(m,0x70ca13,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x70ca15
{
Step s(m,0x70ca15,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70ca51;
}
// guest 0x70ca17
{
Step s(m,0x70ca17,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70ca1a
{
Step s(m,0x70ca1a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca1b
{
Step s(m,0x70ca1b,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca1c
{
Step s(m,0x70ca1c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca1d
{
Step s(m,0x70ca1d,5);
return s.call(0x70ca10,0x6fbe60,0x70ca22);
}
L70ca22:
// guest 0x70ca22
{
Step s(m,0x70ca22,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x70ca24
{
Step s(m,0x70ca24,3);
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
// guest 0x70ca27
{
Step s(m,0x70ca27,2);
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
// guest 0x70ca29
{
Step s(m,0x70ca29,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L70ca4c;
}
// guest 0x70ca2b
{
Step s(m,0x70ca2b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70ca2e
{
Step s(m,0x70ca2e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70ca31
{
Step s(m,0x70ca31,5);
s.put(0,4,s.load(0xa178f0u,4));
s.retire();
}
// guest 0x70ca36
{
Step s(m,0x70ca36,3);
s.set_flag(512,carry(s.reg(24,4),0x14u,32));
s.set_flag(516,((s.reg(24,4)^0x14u^(s.reg(24,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x14u,32));
s.put(24,4,add(s.reg(24,4),0x14u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70ca39
{
Step s(m,0x70ca39,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca3a
{
Step s(m,0x70ca3a,3);
s.set_flag(512,carry(s.reg(8,4),0x14u,32));
s.set_flag(516,((s.reg(8,4)^0x14u^(s.reg(8,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x14u,32));
s.put(8,4,add(s.reg(8,4),0x14u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x70ca3d
{
Step s(m,0x70ca3d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca3e
{
Step s(m,0x70ca3e,5);
[[maybe_unused]] const Word t0=0x8d81d0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca43
{
Step s(m,0x70ca43,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca44
{
Step s(m,0x70ca44,5);
return s.call(0x70ca10,0x6e15d0,0x70ca49);
}
L70ca49:
// guest 0x70ca49
{
Step s(m,0x70ca49,3);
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
L70ca4c:
// guest 0x70ca4c
{
Step s(m,0x70ca4c,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x70ca4e
{
Step s(m,0x70ca4e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70ca4f
{
Step s(m,0x70ca4f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70ca50
{
Step s(m,0x70ca50,1);
return s.ret(0);
}
L70ca51:
// guest 0x70ca51
{
Step s(m,0x70ca51,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70ca54
{
Step s(m,0x70ca54,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca55
{
Step s(m,0x70ca55,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca56
{
Step s(m,0x70ca56,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ca57
{
Step s(m,0x70ca57,5);
return s.call(0x70ca10,0x6fbd90,0x70ca5c);
}
L70ca5c:
// guest 0x70ca5c
{
Step s(m,0x70ca5c,3);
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
// guest 0x70ca5f
{
Step s(m,0x70ca5f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70ca60
{
Step s(m,0x70ca60,1);
return s.ret(0);
}
}
Transfer fn_70d610(Machine& m,u32 pc){
switch(pc){
case 0x70d610:goto L70d610;
case 0x70d634:goto L70d634;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d610:
// guest 0x70d610
{
Step s(m,0x70d610,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d611
{
Step s(m,0x70d611,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d615
{
Step s(m,0x70d615,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d616
{
Step s(m,0x70d616,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d617
{
Step s(m,0x70d617,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d61b
{
Step s(m,0x70d61b,5);
[[maybe_unused]] const Word t0=0x8d04bcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d620
{
Step s(m,0x70d620,5);
[[maybe_unused]] const Word t0=0x8d04dcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d625
{
Step s(m,0x70d625,5);
s.put(24,4,0x702670u);
s.retire();
}
// guest 0x70d62a
{
Step s(m,0x70d62a,5);
s.put(0,4,0x8d022cu);
s.retire();
}
// guest 0x70d62f
{
Step s(m,0x70d62f,5);
return s.call(0x70d610,0x70cf40,0x70d634);
}
L70d634:
// guest 0x70d634
{
Step s(m,0x70d634,3);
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
// guest 0x70d637
{
Step s(m,0x70d637,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d638
{
Step s(m,0x70d638,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d639
{
Step s(m,0x70d639,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d63a
{
Step s(m,0x70d63a,1);
return s.ret(0);
}
}
Transfer fn_70d640(Machine& m,u32 pc){
switch(pc){
case 0x70d640:goto L70d640;
case 0x70d664:goto L70d664;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d640:
// guest 0x70d640
{
Step s(m,0x70d640,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d641
{
Step s(m,0x70d641,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d645
{
Step s(m,0x70d645,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d646
{
Step s(m,0x70d646,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d647
{
Step s(m,0x70d647,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d64b
{
Step s(m,0x70d64b,5);
[[maybe_unused]] const Word t0=0x8d04fcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d650
{
Step s(m,0x70d650,5);
[[maybe_unused]] const Word t0=0x8d0520u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d655
{
Step s(m,0x70d655,5);
s.put(24,4,0x7026a0u);
s.retire();
}
// guest 0x70d65a
{
Step s(m,0x70d65a,5);
s.put(0,4,0x8d024cu);
s.retire();
}
// guest 0x70d65f
{
Step s(m,0x70d65f,5);
return s.call(0x70d640,0x70cf40,0x70d664);
}
L70d664:
// guest 0x70d664
{
Step s(m,0x70d664,3);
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
// guest 0x70d667
{
Step s(m,0x70d667,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d668
{
Step s(m,0x70d668,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d669
{
Step s(m,0x70d669,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d66a
{
Step s(m,0x70d66a,1);
return s.ret(0);
}
}
Transfer fn_70d670(Machine& m,u32 pc){
switch(pc){
case 0x70d670:goto L70d670;
case 0x70d694:goto L70d694;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d670:
// guest 0x70d670
{
Step s(m,0x70d670,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d671
{
Step s(m,0x70d671,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d675
{
Step s(m,0x70d675,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d676
{
Step s(m,0x70d676,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d677
{
Step s(m,0x70d677,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d67b
{
Step s(m,0x70d67b,5);
[[maybe_unused]] const Word t0=0x8d0540u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d680
{
Step s(m,0x70d680,5);
[[maybe_unused]] const Word t0=0x8d0564u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d685
{
Step s(m,0x70d685,5);
s.put(24,4,0x7026d0u);
s.retire();
}
// guest 0x70d68a
{
Step s(m,0x70d68a,5);
s.put(0,4,0x8d0270u);
s.retire();
}
// guest 0x70d68f
{
Step s(m,0x70d68f,5);
return s.call(0x70d670,0x70cf40,0x70d694);
}
L70d694:
// guest 0x70d694
{
Step s(m,0x70d694,3);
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
// guest 0x70d697
{
Step s(m,0x70d697,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d698
{
Step s(m,0x70d698,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d699
{
Step s(m,0x70d699,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d69a
{
Step s(m,0x70d69a,1);
return s.ret(0);
}
}
Transfer fn_70d6a0(Machine& m,u32 pc){
switch(pc){
case 0x70d6a0:goto L70d6a0;
case 0x70d6c4:goto L70d6c4;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d6a0:
// guest 0x70d6a0
{
Step s(m,0x70d6a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6a1
{
Step s(m,0x70d6a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d6a5
{
Step s(m,0x70d6a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6a6
{
Step s(m,0x70d6a6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6a7
{
Step s(m,0x70d6a7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d6ab
{
Step s(m,0x70d6ab,5);
[[maybe_unused]] const Word t0=0x8d05d8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6b0
{
Step s(m,0x70d6b0,5);
[[maybe_unused]] const Word t0=0x8d0600u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6b5
{
Step s(m,0x70d6b5,5);
s.put(24,4,0x7026f0u);
s.retire();
}
// guest 0x70d6ba
{
Step s(m,0x70d6ba,5);
s.put(0,4,0x8d02c0u);
s.retire();
}
// guest 0x70d6bf
{
Step s(m,0x70d6bf,5);
return s.call(0x70d6a0,0x70cf40,0x70d6c4);
}
L70d6c4:
// guest 0x70d6c4
{
Step s(m,0x70d6c4,3);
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
// guest 0x70d6c7
{
Step s(m,0x70d6c7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d6c8
{
Step s(m,0x70d6c8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d6c9
{
Step s(m,0x70d6c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d6ca
{
Step s(m,0x70d6ca,1);
return s.ret(0);
}
}
Transfer fn_70d6d0(Machine& m,u32 pc){
switch(pc){
case 0x70d6d0:goto L70d6d0;
case 0x70d6f4:goto L70d6f4;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d6d0:
// guest 0x70d6d0
{
Step s(m,0x70d6d0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6d1
{
Step s(m,0x70d6d1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d6d5
{
Step s(m,0x70d6d5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6d6
{
Step s(m,0x70d6d6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6d7
{
Step s(m,0x70d6d7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d6db
{
Step s(m,0x70d6db,5);
[[maybe_unused]] const Word t0=0x8d0588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6e0
{
Step s(m,0x70d6e0,5);
[[maybe_unused]] const Word t0=0x8d05b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d6e5
{
Step s(m,0x70d6e5,5);
s.put(24,4,0x702710u);
s.retire();
}
// guest 0x70d6ea
{
Step s(m,0x70d6ea,5);
s.put(0,4,0x8d0298u);
s.retire();
}
// guest 0x70d6ef
{
Step s(m,0x70d6ef,5);
return s.call(0x70d6d0,0x70cf40,0x70d6f4);
}
L70d6f4:
// guest 0x70d6f4
{
Step s(m,0x70d6f4,3);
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
// guest 0x70d6f7
{
Step s(m,0x70d6f7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d6f8
{
Step s(m,0x70d6f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d6f9
{
Step s(m,0x70d6f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d6fa
{
Step s(m,0x70d6fa,1);
return s.ret(0);
}
}
Transfer fn_70d700(Machine& m,u32 pc){
switch(pc){
case 0x70d700:goto L70d700;
case 0x70d724:goto L70d724;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d700:
// guest 0x70d700
{
Step s(m,0x70d700,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d701
{
Step s(m,0x70d701,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d705
{
Step s(m,0x70d705,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d706
{
Step s(m,0x70d706,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d707
{
Step s(m,0x70d707,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d70b
{
Step s(m,0x70d70b,5);
[[maybe_unused]] const Word t0=0x8d0888u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d710
{
Step s(m,0x70d710,5);
[[maybe_unused]] const Word t0=0x8d0b68u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d715
{
Step s(m,0x70d715,5);
s.put(24,4,0x7027d0u);
s.retire();
}
// guest 0x70d71a
{
Step s(m,0x70d71a,5);
s.put(0,4,0x8d08d0u);
s.retire();
}
// guest 0x70d71f
{
Step s(m,0x70d71f,5);
return s.call(0x70d700,0x70cf40,0x70d724);
}
L70d724:
// guest 0x70d724
{
Step s(m,0x70d724,3);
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
// guest 0x70d727
{
Step s(m,0x70d727,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d728
{
Step s(m,0x70d728,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d729
{
Step s(m,0x70d729,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d72a
{
Step s(m,0x70d72a,1);
return s.ret(0);
}
}
Transfer fn_70d730(Machine& m,u32 pc){
switch(pc){
case 0x70d730:goto L70d730;
case 0x70d754:goto L70d754;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d730:
// guest 0x70d730
{
Step s(m,0x70d730,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d731
{
Step s(m,0x70d731,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d735
{
Step s(m,0x70d735,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d736
{
Step s(m,0x70d736,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d737
{
Step s(m,0x70d737,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d73b
{
Step s(m,0x70d73b,5);
[[maybe_unused]] const Word t0=0x8d0844u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d740
{
Step s(m,0x70d740,5);
[[maybe_unused]] const Word t0=0x8d0868u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d745
{
Step s(m,0x70d745,5);
s.put(24,4,0x702730u);
s.retire();
}
// guest 0x70d74a
{
Step s(m,0x70d74a,5);
s.put(0,4,0x8d0368u);
s.retire();
}
// guest 0x70d74f
{
Step s(m,0x70d74f,5);
return s.call(0x70d730,0x70cf40,0x70d754);
}
L70d754:
// guest 0x70d754
{
Step s(m,0x70d754,3);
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
// guest 0x70d757
{
Step s(m,0x70d757,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d758
{
Step s(m,0x70d758,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d759
{
Step s(m,0x70d759,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d75a
{
Step s(m,0x70d75a,1);
return s.ret(0);
}
}
Transfer fn_70d760(Machine& m,u32 pc){
switch(pc){
case 0x70d760:goto L70d760;
case 0x70d784:goto L70d784;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d760:
// guest 0x70d760
{
Step s(m,0x70d760,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d761
{
Step s(m,0x70d761,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d765
{
Step s(m,0x70d765,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d766
{
Step s(m,0x70d766,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d767
{
Step s(m,0x70d767,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d76b
{
Step s(m,0x70d76b,5);
[[maybe_unused]] const Word t0=0x8d0b24u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d770
{
Step s(m,0x70d770,5);
[[maybe_unused]] const Word t0=0x8d0b48u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d775
{
Step s(m,0x70d775,5);
s.put(24,4,0x704610u);
s.retire();
}
// guest 0x70d77a
{
Step s(m,0x70d77a,5);
s.put(0,4,0x8d08acu);
s.retire();
}
// guest 0x70d77f
{
Step s(m,0x70d77f,5);
return s.call(0x70d760,0x70cf40,0x70d784);
}
L70d784:
// guest 0x70d784
{
Step s(m,0x70d784,3);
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
// guest 0x70d787
{
Step s(m,0x70d787,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d788
{
Step s(m,0x70d788,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d789
{
Step s(m,0x70d789,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d78a
{
Step s(m,0x70d78a,1);
return s.ret(0);
}
}
Transfer fn_70d790(Machine& m,u32 pc){
switch(pc){
case 0x70d790:goto L70d790;
case 0x70d7b4:goto L70d7b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d790:
// guest 0x70d790
{
Step s(m,0x70d790,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d791
{
Step s(m,0x70d791,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d795
{
Step s(m,0x70d795,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d796
{
Step s(m,0x70d796,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d797
{
Step s(m,0x70d797,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d79b
{
Step s(m,0x70d79b,5);
[[maybe_unused]] const Word t0=0x8d07d0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7a0
{
Step s(m,0x70d7a0,5);
[[maybe_unused]] const Word t0=0x8d07f4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7a5
{
Step s(m,0x70d7a5,5);
s.put(24,4,0x702750u);
s.retire();
}
// guest 0x70d7aa
{
Step s(m,0x70d7aa,5);
s.put(0,4,0x8d032cu);
s.retire();
}
// guest 0x70d7af
{
Step s(m,0x70d7af,5);
return s.call(0x70d790,0x70cf40,0x70d7b4);
}
L70d7b4:
// guest 0x70d7b4
{
Step s(m,0x70d7b4,3);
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
// guest 0x70d7b7
{
Step s(m,0x70d7b7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d7b8
{
Step s(m,0x70d7b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d7b9
{
Step s(m,0x70d7b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d7ba
{
Step s(m,0x70d7ba,1);
return s.ret(0);
}
}
Transfer fn_70d7c0(Machine& m,u32 pc){
switch(pc){
case 0x70d7c0:goto L70d7c0;
case 0x70d7e4:goto L70d7e4;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d7c0:
// guest 0x70d7c0
{
Step s(m,0x70d7c0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7c1
{
Step s(m,0x70d7c1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d7c5
{
Step s(m,0x70d7c5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7c6
{
Step s(m,0x70d7c6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7c7
{
Step s(m,0x70d7c7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d7cb
{
Step s(m,0x70d7cb,5);
[[maybe_unused]] const Word t0=0x8d078cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7d0
{
Step s(m,0x70d7d0,5);
[[maybe_unused]] const Word t0=0x8d07b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7d5
{
Step s(m,0x70d7d5,5);
s.put(24,4,0x7028a0u);
s.retire();
}
// guest 0x70d7da
{
Step s(m,0x70d7da,5);
s.put(0,4,0x8d0308u);
s.retire();
}
// guest 0x70d7df
{
Step s(m,0x70d7df,5);
return s.call(0x70d7c0,0x70cf40,0x70d7e4);
}
L70d7e4:
// guest 0x70d7e4
{
Step s(m,0x70d7e4,3);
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
// guest 0x70d7e7
{
Step s(m,0x70d7e7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d7e8
{
Step s(m,0x70d7e8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d7e9
{
Step s(m,0x70d7e9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d7ea
{
Step s(m,0x70d7ea,1);
return s.ret(0);
}
}
Transfer fn_70d7f0(Machine& m,u32 pc){
switch(pc){
case 0x70d7f0:goto L70d7f0;
case 0x70d814:goto L70d814;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d7f0:
// guest 0x70d7f0
{
Step s(m,0x70d7f0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7f1
{
Step s(m,0x70d7f1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d7f5
{
Step s(m,0x70d7f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7f6
{
Step s(m,0x70d7f6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d7f7
{
Step s(m,0x70d7f7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d7fb
{
Step s(m,0x70d7fb,5);
[[maybe_unused]] const Word t0=0x8d01d8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d800
{
Step s(m,0x70d800,5);
[[maybe_unused]] const Word t0=0x8d0204u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d805
{
Step s(m,0x70d805,5);
s.put(24,4,0x702770u);
s.retire();
}
// guest 0x70d80a
{
Step s(m,0x70d80a,5);
s.put(0,4,0x8d0154u);
s.retire();
}
// guest 0x70d80f
{
Step s(m,0x70d80f,5);
return s.call(0x70d7f0,0x70cf40,0x70d814);
}
L70d814:
// guest 0x70d814
{
Step s(m,0x70d814,3);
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
// guest 0x70d817
{
Step s(m,0x70d817,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d818
{
Step s(m,0x70d818,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d819
{
Step s(m,0x70d819,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d81a
{
Step s(m,0x70d81a,1);
return s.ret(0);
}
}
Transfer fn_70d820(Machine& m,u32 pc){
switch(pc){
case 0x70d820:goto L70d820;
case 0x70d844:goto L70d844;
default: throw Fault{Stop::unknown_pc,pc};
}
L70d820:
// guest 0x70d820
{
Step s(m,0x70d820,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d821
{
Step s(m,0x70d821,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x70d825
{
Step s(m,0x70d825,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d826
{
Step s(m,0x70d826,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d827
{
Step s(m,0x70d827,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70d82b
{
Step s(m,0x70d82b,5);
[[maybe_unused]] const Word t0=0x8d0180u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d830
{
Step s(m,0x70d830,5);
[[maybe_unused]] const Word t0=0x8d01acu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70d835
{
Step s(m,0x70d835,5);
s.put(24,4,0x7027a0u);
s.retire();
}
// guest 0x70d83a
{
Step s(m,0x70d83a,5);
s.put(0,4,0x8d0124u);
s.retire();
}
// guest 0x70d83f
{
Step s(m,0x70d83f,5);
return s.call(0x70d820,0x70cf40,0x70d844);
}
L70d844:
// guest 0x70d844
{
Step s(m,0x70d844,3);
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
// guest 0x70d847
{
Step s(m,0x70d847,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70d848
{
Step s(m,0x70d848,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70d849
{
Step s(m,0x70d849,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x70d84a
{
Step s(m,0x70d84a,1);
return s.ret(0);
}
}
Transfer fn_70e000(Machine& m,u32 pc){
switch(pc){
case 0x70e000:goto L70e000;
case 0x70e00b:goto L70e00b;
case 0x70e021:goto L70e021;
case 0x70e084:goto L70e084;
case 0x70e0bb:goto L70e0bb;
default: throw Fault{Stop::unknown_pc,pc};
}
L70e000:
// guest 0x70e000
{
Step s(m,0x70e000,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e001
{
Step s(m,0x70e001,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x70e005
{
Step s(m,0x70e005,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e006
{
Step s(m,0x70e006,5);
return s.call(0x70e000,0x6df870,0x70e00b);
}
L70e00b:
// guest 0x70e00b
{
Step s(m,0x70e00b,3);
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
// guest 0x70e00e
{
Step s(m,0x70e00e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e010
{
Step s(m,0x70e010,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e028;
}
// guest 0x70e012
{
Step s(m,0x70e012,5);
[[maybe_unused]] const Word t0=0x885u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e017
{
Step s(m,0x70e017,5);
[[maybe_unused]] const Word t0=0x8d80a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e01c
{
Step s(m,0x70e01c,5);
return s.call(0x70e000,0x6e1dc0,0x70e021);
}
L70e021:
// guest 0x70e021
{
Step s(m,0x70e021,3);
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
// guest 0x70e024
{
Step s(m,0x70e024,2);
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
// guest 0x70e026
{
Step s(m,0x70e026,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70e027
{
Step s(m,0x70e027,1);
return s.ret(0);
}
L70e028:
// guest 0x70e028
{
Step s(m,0x70e028,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e029
{
Step s(m,0x70e029,6);
s.put(24,4,s.load(0xa6d37cu,4));
s.retire();
}
// guest 0x70e02f
{
Step s(m,0x70e02f,2);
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
// guest 0x70e031
{
Step s(m,0x70e031,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e0b1;
}
// guest 0x70e033
{
Step s(m,0x70e033,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e036
{
Step s(m,0x70e036,5);
s.store(0xa6d37cu,4,s.reg(0,4));
s.retire();
}
// guest 0x70e03b
{
Step s(m,0x70e03b,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=0xa1ed20u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e042
{
Step s(m,0x70e042,6);
[[maybe_unused]] const Word t0=0x1u;
s.store(s.reg(24,4),4,t0);
s.retire();
}
L70e048:
// guest 0x70e048
{
Step s(m,0x70e048,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e04c
{
Step s(m,0x70e04c,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e053
{
Step s(m,0x70e053,3);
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
// guest 0x70e056
{
Step s(m,0x70e056,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e058
{
Step s(m,0x70e058,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e05b
{
Step s(m,0x70e05b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e060;
}
// guest 0x70e05d
{
Step s(m,0x70e05d,3);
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
L70e060:
// guest 0x70e060
{
Step s(m,0x70e060,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e063
{
Step s(m,0x70e063,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e067
{
Step s(m,0x70e067,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e069
{
Step s(m,0x70e069,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e06e;
}
// guest 0x70e06b
{
Step s(m,0x70e06b,3);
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
L70e06e:
// guest 0x70e06e
{
Step s(m,0x70e06e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfffffff0u,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x70e071
{
Step s(m,0x70e071,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e074
{
Step s(m,0x70e074,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xfffffffeu,32));
s.set_flag(516,((t2^0xfffffffeu^(t2-0xfffffffeu))>>4)&1);
s.set_flag(523,sborrow(t2,0xfffffffeu,32));
[[maybe_unused]] const Word t5=sub(t2,0xfffffffeu,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x70e078
{
Step s(m,0x70e078,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e087;
}
// guest 0x70e07a
{
Step s(m,0x70e07a,5);
[[maybe_unused]] const Word t0=0x8d0e04u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e07f
{
Step s(m,0x70e07f,5);
return s.call(0x70e000,0x6e86f0,0x70e084);
}
L70e084:
// guest 0x70e084
{
Step s(m,0x70e084,3);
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
L70e087:
// guest 0x70e087
{
Step s(m,0x70e087,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0xfffffffdu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e08e
{
Step s(m,0x70e08e,6);
s.put(4,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x70e094
{
Step s(m,0x70e094,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x70e096
{
Step s(m,0x70e096,6);
s.put(8,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x70e09c
{
Step s(m,0x70e09c,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e09f
{
Step s(m,0x70e09f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e0a2
{
Step s(m,0x70e0a2,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x70e0a4
{
Step s(m,0x70e0a4,5);
s.put(0,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x70e0a9
{
Step s(m,0x70e0a9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e0ac
{
Step s(m,0x70e0ac,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x70e0ae
{
Step s(m,0x70e0ae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70e0af
{
Step s(m,0x70e0af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70e0b0
{
Step s(m,0x70e0b0,1);
return s.ret(0);
}
L70e0b1:
// guest 0x70e0b1
{
Step s(m,0x70e0b1,5);
[[maybe_unused]] const Word t0=0xa1ed20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e0b6
{
Step s(m,0x70e0b6,5);
return s.call(0x70e000,0x6fef30,0x70e0bb);
}
L70e0bb:
// guest 0x70e0bb
{
Step s(m,0x70e0bb,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x70e0bd
{
Step s(m,0x70e0bd,3);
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
// guest 0x70e0c0
{
Step s(m,0x70e0c0,2);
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
// guest 0x70e0c2
{
Step s(m,0x70e0c2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e048;
}
// guest 0x70e0c4
{
Step s(m,0x70e0c4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x70e0c5
{
Step s(m,0x70e0c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x70e0c6
{
Step s(m,0x70e0c6,1);
return s.ret(0);
}
}
Transfer fn_70e190(Machine& m,u32 pc){
switch(pc){
case 0x70e190:goto L70e190;
case 0x70e1aa:goto L70e1aa;
case 0x70e1d2:goto L70e1d2;
case 0x70e1e3:goto L70e1e3;
case 0x70e1fa:goto L70e1fa;
case 0x70e232:goto L70e232;
case 0x70e247:goto L70e247;
default: throw Fault{Stop::unknown_pc,pc};
}
L70e190:
// guest 0x70e190
{
Step s(m,0x70e190,3);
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
// guest 0x70e193
{
Step s(m,0x70e193,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e197
{
Step s(m,0x70e197,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e198
{
Step s(m,0x70e198,5);
[[maybe_unused]] const Word t0=0x8d7fc4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e19d
{
Step s(m,0x70e19d,8);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e1a5
{
Step s(m,0x70e1a5,5);
return s.call(0x70e190,0x6e5c00,0x70e1aa);
}
L70e1aa:
// guest 0x70e1aa
{
Step s(m,0x70e1aa,3);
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
// guest 0x70e1ad
{
Step s(m,0x70e1ad,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e1af
{
Step s(m,0x70e1af,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e1fd;
}
// guest 0x70e1b1
{
Step s(m,0x70e1b1,3);
s.put(4,4,s.reg(16,4));
s.retire();
}
// guest 0x70e1b4
{
Step s(m,0x70e1b4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1b5
{
Step s(m,0x70e1b5,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70e1b9
{
Step s(m,0x70e1b9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x70e1bd
{
Step s(m,0x70e1bd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1be
{
Step s(m,0x70e1be,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x70e1c2
{
Step s(m,0x70e1c2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1c3
{
Step s(m,0x70e1c3,2);
[[maybe_unused]] const Word t0=0x3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1c5
{
Step s(m,0x70e1c5,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1c7
{
Step s(m,0x70e1c7,5);
[[maybe_unused]] const Word t0=0x8d7fc4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1cc
{
Step s(m,0x70e1cc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1cd
{
Step s(m,0x70e1cd,5);
return s.call(0x70e190,0x6e5ad0,0x70e1d2);
}
L70e1d2:
// guest 0x70e1d2
{
Step s(m,0x70e1d2,3);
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
// guest 0x70e1d5
{
Step s(m,0x70e1d5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e1d7
{
Step s(m,0x70e1d7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e1fd;
}
// guest 0x70e1d9
{
Step s(m,0x70e1d9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70e1dd
{
Step s(m,0x70e1dd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1de
{
Step s(m,0x70e1de,5);
return s.call(0x70e190,0x6df870,0x70e1e3);
}
L70e1e3:
// guest 0x70e1e3
{
Step s(m,0x70e1e3,3);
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
// guest 0x70e1e6
{
Step s(m,0x70e1e6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e1e8
{
Step s(m,0x70e1e8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e203;
}
// guest 0x70e1ea
{
Step s(m,0x70e1ea,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x70e1ef
{
Step s(m,0x70e1ef,5);
[[maybe_unused]] const Word t0=0x8d8350u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1f4
{
Step s(m,0x70e1f4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e1f5
{
Step s(m,0x70e1f5,5);
return s.call(0x70e190,0x6e0f80,0x70e1fa);
}
L70e1fa:
// guest 0x70e1fa
{
Step s(m,0x70e1fa,3);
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
L70e1fd:
// guest 0x70e1fd
{
Step s(m,0x70e1fd,2);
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
// guest 0x70e1ff
{
Step s(m,0x70e1ff,3);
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
// guest 0x70e202
{
Step s(m,0x70e202,1);
return s.ret(0);
}
L70e203:
// guest 0x70e203
{
Step s(m,0x70e203,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70e207
{
Step s(m,0x70e207,5);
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
// guest 0x70e20c
{
Step s(m,0x70e20c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x70e20f
{
Step s(m,0x70e20f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e219;
}
// guest 0x70e211
{
Step s(m,0x70e211,2);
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
// guest 0x70e213
{
Step s(m,0x70e213,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x70e217
{
Step s(m,0x70e217,2);
s.retire();
goto L70e21d;
}
L70e219:
// guest 0x70e219
{
Step s(m,0x70e219,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e21b
{
Step s(m,0x70e21b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e23b;
}
L70e21d:
// guest 0x70e21d
{
Step s(m,0x70e21d,2);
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
// guest 0x70e21f
{
Step s(m,0x70e21f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e23b;
}
// guest 0x70e221
{
Step s(m,0x70e221,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x70e227
{
Step s(m,0x70e227,5);
[[maybe_unused]] const Word t0=0x8d8324u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e22c
{
Step s(m,0x70e22c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e22d
{
Step s(m,0x70e22d,5);
return s.call(0x70e190,0x6e0f80,0x70e232);
}
L70e232:
// guest 0x70e232
{
Step s(m,0x70e232,3);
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
// guest 0x70e235
{
Step s(m,0x70e235,2);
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
// guest 0x70e237
{
Step s(m,0x70e237,3);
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
// guest 0x70e23a
{
Step s(m,0x70e23a,1);
return s.ret(0);
}
L70e23b:
// guest 0x70e23b
{
Step s(m,0x70e23b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x70e23f
{
Step s(m,0x70e23f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e240
{
Step s(m,0x70e240,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e241
{
Step s(m,0x70e241,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e242
{
Step s(m,0x70e242,5);
return s.call(0x70e190,0x70e000,0x70e247);
}
L70e247:
// guest 0x70e247
{
Step s(m,0x70e247,3);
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
// guest 0x70e24a
{
Step s(m,0x70e24a,3);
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
// guest 0x70e24d
{
Step s(m,0x70e24d,1);
return s.ret(0);
}
}
Transfer fn_70e820(Machine& m,u32 pc){
switch(pc){
case 0x70e820:goto L70e820;
case 0x70e83f:goto L70e83f;
default: throw Fault{Stop::unknown_pc,pc};
}
L70e820:
// guest 0x70e820
{
Step s(m,0x70e820,5);
s.put(0,4,s.load(0xa6d37cu,4));
s.retire();
}
// guest 0x70e825
{
Step s(m,0x70e825,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e827
{
Step s(m,0x70e827,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L70e84b;
}
// guest 0x70e829
{
Step s(m,0x70e829,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L70e830:
// guest 0x70e830
{
Step s(m,0x70e830,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70e833
{
Step s(m,0x70e833,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70e834
{
Step s(m,0x70e834,6);
s.store(0xa6d37cu,4,s.reg(4,4));
s.retire();
}
// guest 0x70e83a
{
Step s(m,0x70e83a,5);
return s.call(0x70e820,0x6fefd0,0x70e83f);
}
L70e83f:
// guest 0x70e83f
{
Step s(m,0x70e83f,5);
s.put(0,4,s.load(0xa6d37cu,4));
s.retire();
}
// guest 0x70e844
{
Step s(m,0x70e844,3);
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
// guest 0x70e847
{
Step s(m,0x70e847,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70e849
{
Step s(m,0x70e849,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70e830;
}
L70e84b:
// guest 0x70e84b
{
Step s(m,0x70e84b,1);
return s.ret(0);
}
}
Transfer fn_70ebb0(Machine& m,u32 pc){
switch(pc){
case 0x70ebb0:goto L70ebb0;
case 0x70ebdb:goto L70ebdb;
case 0x70ebf9:goto L70ebf9;
default: throw Fault{Stop::unknown_pc,pc};
}
L70ebb0:
// guest 0x70ebb0
{
Step s(m,0x70ebb0,3);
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
// guest 0x70ebb3
{
Step s(m,0x70ebb3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x70ebb7
{
Step s(m,0x70ebb7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebb8
{
Step s(m,0x70ebb8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70ebbc
{
Step s(m,0x70ebbc,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x70ebc0
{
Step s(m,0x70ebc0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebc1
{
Step s(m,0x70ebc1,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70ebc5
{
Step s(m,0x70ebc5,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x70ebc9
{
Step s(m,0x70ebc9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebca
{
Step s(m,0x70ebca,5);
[[maybe_unused]] const Word t0=0xa1e94cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebcf
{
Step s(m,0x70ebcf,5);
[[maybe_unused]] const Word t0=0x8d84a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebd4
{
Step s(m,0x70ebd4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebd5
{
Step s(m,0x70ebd5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebd6
{
Step s(m,0x70ebd6,5);
return s.call(0x70ebb0,0x6e7b00,0x70ebdb);
}
L70ebdb:
// guest 0x70ebdb
{
Step s(m,0x70ebdb,3);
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
// guest 0x70ebde
{
Step s(m,0x70ebde,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x70ebe0
{
Step s(m,0x70ebe0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L70ebe6;
}
// guest 0x70ebe2
{
Step s(m,0x70ebe2,3);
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
// guest 0x70ebe5
{
Step s(m,0x70ebe5,1);
return s.ret(0);
}
L70ebe6:
// guest 0x70ebe6
{
Step s(m,0x70ebe6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x70ebe9
{
Step s(m,0x70ebe9,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x70ebed
{
Step s(m,0x70ebed,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x70ebf1
{
Step s(m,0x70ebf1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebf2
{
Step s(m,0x70ebf2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebf3
{
Step s(m,0x70ebf3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x70ebf4
{
Step s(m,0x70ebf4,5);
return s.call(0x70ebb0,0x70e850,0x70ebf9);
}
L70ebf9:
// guest 0x70ebf9
{
Step s(m,0x70ebf9,3);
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
// guest 0x70ebfc
{
Step s(m,0x70ebfc,3);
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
// guest 0x70ebff
{
Step s(m,0x70ebff,1);
return s.ret(0);
}
}
}
