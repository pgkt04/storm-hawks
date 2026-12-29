#include "machine.hpp"
namespace pcode::integer {
Transfer fn_7500c0(Machine& m,u32 pc){
switch(pc){
case 0x7500c0:goto L7500c0;
case 0x7500ce:goto L7500ce;
default: throw Fault{Stop::unknown_pc,pc};
}
L7500c0:
// guest 0x7500c0
{
Step s(m,0x7500c0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7500c1
{
Step s(m,0x7500c1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7500c5
{
Step s(m,0x7500c5,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7500c7
{
Step s(m,0x7500c7,2);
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
// guest 0x7500c9
{
Step s(m,0x7500c9,5);
return s.call(0x7500c0,0x74fbd0,0x7500ce);
}
L7500ce:
// guest 0x7500ce
{
Step s(m,0x7500ce,3);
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
// guest 0x7500d1
{
Step s(m,0x7500d1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7500d2
{
Step s(m,0x7500d2,1);
return s.ret(0);
}
}
Transfer fn_750160(Machine& m,u32 pc){
switch(pc){
case 0x750160:goto L750160;
default: throw Fault{Stop::unknown_pc,pc};
}
L750160:
// guest 0x750160
{
Step s(m,0x750160,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x750164
{
Step s(m,0x750164,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x750167
{
Step s(m,0x750167,2);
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
// guest 0x750169
{
Step s(m,0x750169,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L750193;
}
// guest 0x75016b
{
Step s(m,0x75016b,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x24u,32);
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
// guest 0x75016f
{
Step s(m,0x75016f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L750193;
}
// guest 0x750171
{
Step s(m,0x750171,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x44u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x750174
{
Step s(m,0x750174,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x750176
{
Step s(m,0x750176,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L750193;
}
// guest 0x750178
{
Step s(m,0x750178,3);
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
// guest 0x75017b
{
Step s(m,0x75017b,2);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L750193;
}
// guest 0x75017d
{
Step s(m,0x75017d,4);
[[maybe_unused]] const Word t0=add(0x12u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x750181
{
Step s(m,0x750181,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(4,4,t1);
s.retire();
}
L750184:
// guest 0x750184
{
Step s(m,0x750184,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x78u,32));
s.set_flag(516,((t1^0x78u^(t1-0x78u))>>4)&1);
s.set_flag(523,sborrow(t1,0x78u,32));
[[maybe_unused]] const Word t4=sub(t1,0x78u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x750187
{
Step s(m,0x750187,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L750196;
}
// guest 0x750189
{
Step s(m,0x750189,3);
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
// guest 0x75018c
{
Step s(m,0x75018c,3);
s.set_flag(512,less(s.reg(4,4),0xcu,32));
s.set_flag(516,((s.reg(4,4)^0xcu^(s.reg(4,4)-0xcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0xcu,32));
s.put(4,4,sub(s.reg(4,4),0xcu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75018f
{
Step s(m,0x75018f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x750191
{
Step s(m,0x750191,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L750184;
}
L750193:
// guest 0x750193
{
Step s(m,0x750193,2);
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
// guest 0x750195
{
Step s(m,0x750195,1);
return s.ret(0);
}
L750196:
// guest 0x750196
{
Step s(m,0x750196,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x75019b
{
Step s(m,0x75019b,1);
return s.ret(0);
}
}
Transfer fn_750380(Machine& m,u32 pc){
switch(pc){
case 0x750380:goto L750380;
case 0x75038b:goto L75038b;
case 0x7503b8:goto L7503b8;
default: throw Fault{Stop::unknown_pc,pc};
}
L750380:
// guest 0x750380
{
Step s(m,0x750380,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x750381
{
Step s(m,0x750381,5);
[[maybe_unused]] const Word t0=0xa2f030u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x750386
{
Step s(m,0x750386,5);
return s.call(0x750380,0x6fef30,0x75038b);
}
L75038b:
// guest 0x75038b
{
Step s(m,0x75038b,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x75038d
{
Step s(m,0x75038d,3);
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
// guest 0x750390
{
Step s(m,0x750390,2);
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
// guest 0x750392
{
Step s(m,0x750392,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L750396;
}
// guest 0x750394
{
Step s(m,0x750394,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x750395
{
Step s(m,0x750395,1);
return s.ret(0);
}
L750396:
// guest 0x750396
{
Step s(m,0x750396,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75039a
{
Step s(m,0x75039a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75039c
{
Step s(m,0x75039c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75039f
{
Step s(m,0x75039f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7503a4;
}
// guest 0x7503a1
{
Step s(m,0x7503a1,3);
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
L7503a4:
// guest 0x7503a4
{
Step s(m,0x7503a4,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xfffffff8u,32);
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
// guest 0x7503a8
{
Step s(m,0x7503a8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7503a9
{
Step s(m,0x7503a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xfffffff0u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x7503ac
{
Step s(m,0x7503ac,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7503bb;
}
// guest 0x7503ae
{
Step s(m,0x7503ae,5);
[[maybe_unused]] const Word t0=0x8d0e04u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7503b3
{
Step s(m,0x7503b3,5);
return s.call(0x750380,0x6e86f0,0x7503b8);
}
L7503b8:
// guest 0x7503b8
{
Step s(m,0x7503b8,3);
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
L7503bb:
// guest 0x7503bb
{
Step s(m,0x7503bb,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=0xfffffffdu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7503c2
{
Step s(m,0x7503c2,5);
s.put(0,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x7503c7
{
Step s(m,0x7503c7,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x7503c9
{
Step s(m,0x7503c9,6);
s.put(4,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x7503cf
{
Step s(m,0x7503cf,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7503d2
{
Step s(m,0x7503d2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7503d5
{
Step s(m,0x7503d5,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x7503d7
{
Step s(m,0x7503d7,6);
s.put(8,4,s.load(0xa1d558u,4));
s.retire();
}
// guest 0x7503dd
{
Step s(m,0x7503dd,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7503e0
{
Step s(m,0x7503e0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7503e1
{
Step s(m,0x7503e1,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7503e3
{
Step s(m,0x7503e3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7503e4
{
Step s(m,0x7503e4,1);
return s.ret(0);
}
}
Transfer fn_7503f0(Machine& m,u32 pc){
switch(pc){
case 0x7503f0:goto L7503f0;
case 0x750409:goto L750409;
default: throw Fault{Stop::unknown_pc,pc};
}
L7503f0:
// guest 0x7503f0
{
Step s(m,0x7503f0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7503f4
{
Step s(m,0x7503f4,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa2f030u,32));
s.set_flag(516,((t2^0xa2f030u^(t2-0xa2f030u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa2f030u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa2f030u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7503fb
{
Step s(m,0x7503fb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75040f;
}
// guest 0x7503fd
{
Step s(m,0x7503fd,2);
[[maybe_unused]] const Word t0=0x18u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7503ff
{
Step s(m,0x7503ff,5);
[[maybe_unused]] const Word t0=0x8dee08u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x750404
{
Step s(m,0x750404,5);
return s.call(0x7503f0,0x6e1dc0,0x750409);
}
L750409:
// guest 0x750409
{
Step s(m,0x750409,3);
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
// guest 0x75040c
{
Step s(m,0x75040c,2);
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
// guest 0x75040e
{
Step s(m,0x75040e,1);
return s.ret(0);
}
L75040f:
// guest 0x75040f
{
Step s(m,0x75040f,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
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
// guest 0x750413
{
Step s(m,0x750413,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75041b;
}
// guest 0x750415
{
Step s(m,0x750415,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x750418
{
Step s(m,0x750418,3);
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
L75041b:
// guest 0x75041b
{
Step s(m,0x75041b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75041e
{
Step s(m,0x75041e,1);
return s.ret(0);
}
}
Transfer fn_7505c0(Machine& m,u32 pc){
switch(pc){
case 0x7505c0:goto L7505c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7505c0:
// guest 0x7505c0
{
Step s(m,0x7505c0,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x7505c5
{
Step s(m,0x7505c5,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x1eu,32));
s.set_flag(516,((t0^0x1eu^(t0-0x1eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x1eu,32));
[[maybe_unused]] const Word t3=sub(t0,0x1eu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7505c8
{
Step s(m,0x7505c8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L7505df;
}
// guest 0x7505ca
{
Step s(m,0x7505ca,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x1cu,32));
s.set_flag(516,((t0^0x1cu^(t0-0x1cu))>>4)&1);
s.set_flag(523,sborrow(t0,0x1cu,32));
[[maybe_unused]] const Word t3=sub(t0,0x1cu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7505cd
{
Step s(m,0x7505cd,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7505d9;
}
// guest 0x7505cf
{
Step s(m,0x7505cf,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0xau,32));
s.set_flag(516,((t0^0xau^(t0-0xau))>>4)&1);
s.set_flag(523,sborrow(t0,0xau,32));
[[maybe_unused]] const Word t3=sub(t0,0xau,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7505d2
{
Step s(m,0x7505d2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7505d9;
}
// guest 0x7505d4
{
Step s(m,0x7505d4,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0xdu,32));
s.set_flag(516,((t0^0xdu^(t0-0xdu))>>4)&1);
s.set_flag(523,sborrow(t0,0xdu,32));
[[maybe_unused]] const Word t3=sub(t0,0xdu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7505d7
{
Step s(m,0x7505d7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7505f4;
}
L7505d9:
// guest 0x7505d9
{
Step s(m,0x7505d9,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7505de
{
Step s(m,0x7505de,1);
return s.ret(0);
}
L7505df:
// guest 0x7505df
{
Step s(m,0x7505df,5);
s.set_flag(512,less(s.reg(0,4),0x85u,32));
s.set_flag(516,((s.reg(0,4)^0x85u^(s.reg(0,4)-0x85u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x85u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x85u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7505e4
{
Step s(m,0x7505e4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7505d9;
}
// guest 0x7505e6
{
Step s(m,0x7505e6,5);
s.set_flag(512,less(s.reg(0,4),0x2027u,32));
s.set_flag(516,((s.reg(0,4)^0x2027u^(s.reg(0,4)-0x2027u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2027u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2027u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7505eb
{
Step s(m,0x7505eb,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7505f4;
}
// guest 0x7505ed
{
Step s(m,0x7505ed,5);
s.set_flag(512,less(s.reg(0,4),0x2029u,32));
s.set_flag(516,((s.reg(0,4)^0x2029u^(s.reg(0,4)-0x2029u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2029u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2029u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7505f2
{
Step s(m,0x7505f2,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7505d9;
}
L7505f4:
// guest 0x7505f4
{
Step s(m,0x7505f4,2);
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
// guest 0x7505f6
{
Step s(m,0x7505f6,1);
return s.ret(0);
}
}
Transfer fn_7506a0(Machine& m,u32 pc){
switch(pc){
case 0x7506a0:goto L7506a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7506a0:
// guest 0x7506a0
{
Step s(m,0x7506a0,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x7506a5
{
Step s(m,0x7506a5,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x7506a7
{
Step s(m,0x7506a7,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x7506aa
{
Step s(m,0x7506aa,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7506b1
{
Step s(m,0x7506b1,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0xffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7506b6
{
Step s(m,0x7506b6,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x7506b9
{
Step s(m,0x7506b9,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(0,4,zext(t3,8,32));
s.retire();
}
// guest 0x7506c1
{
Step s(m,0x7506c1,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7506c4
{
Step s(m,0x7506c4,8);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee70u,t0,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t4=s.load(t1,1);
[[maybe_unused]] const Word t5=bit_and(t4,0x2u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7506cc
{
Step s(m,0x7506cc,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee68u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7506d3
{
Step s(m,0x7506d3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7506da;
}
// guest 0x7506d5
{
Step s(m,0x7506d5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x6u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7506d9
{
Step s(m,0x7506d9,1);
return s.ret(0);
}
L7506da:
// guest 0x7506da
{
Step s(m,0x7506da,3);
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
// guest 0x7506dd
{
Step s(m,0x7506dd,1);
return s.ret(0);
}
}
Transfer fn_7506e0(Machine& m,u32 pc){
switch(pc){
case 0x7506e0:goto L7506e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7506e0:
// guest 0x7506e0
{
Step s(m,0x7506e0,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x7506e5
{
Step s(m,0x7506e5,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x7506e7
{
Step s(m,0x7506e7,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x7506ea
{
Step s(m,0x7506ea,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7506f1
{
Step s(m,0x7506f1,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0xffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7506f6
{
Step s(m,0x7506f6,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x7506f9
{
Step s(m,0x7506f9,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(0,4,zext(t3,8,32));
s.retire();
}
// guest 0x750701
{
Step s(m,0x750701,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x750704
{
Step s(m,0x750704,8);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee70u,t0,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t4=s.load(t1,1);
[[maybe_unused]] const Word t5=bit_and(t4,0x2u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75070c
{
Step s(m,0x75070c,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee68u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x750713
{
Step s(m,0x750713,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75071d;
}
// guest 0x750715
{
Step s(m,0x750715,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x6u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x750719
{
Step s(m,0x750719,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75071b
{
Step s(m,0x75071b,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L750720;
}
L75071d:
// guest 0x75071d
{
Step s(m,0x75071d,2);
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
// guest 0x75071f
{
Step s(m,0x75071f,1);
return s.ret(0);
}
L750720:
// guest 0x750720
{
Step s(m,0x750720,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x750725
{
Step s(m,0x750725,1);
return s.ret(0);
}
}
Transfer fn_750730(Machine& m,u32 pc){
switch(pc){
case 0x750730:goto L750730;
default: throw Fault{Stop::unknown_pc,pc};
}
L750730:
// guest 0x750730
{
Step s(m,0x750730,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x750735
{
Step s(m,0x750735,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x750737
{
Step s(m,0x750737,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x75073a
{
Step s(m,0x75073a,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x750741
{
Step s(m,0x750741,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0xffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x750746
{
Step s(m,0x750746,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x750749
{
Step s(m,0x750749,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(0,4,zext(t3,8,32));
s.retire();
}
// guest 0x750751
{
Step s(m,0x750751,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x750754
{
Step s(m,0x750754,8);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee70u,t0,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t4=s.load(t1,1);
[[maybe_unused]] const Word t5=bit_and(t4,0x4u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75075c
{
Step s(m,0x75075c,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee68u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x750763
{
Step s(m,0x750763,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75076a;
}
// guest 0x750765
{
Step s(m,0x750765,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x7u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x750769
{
Step s(m,0x750769,1);
return s.ret(0);
}
L75076a:
// guest 0x75076a
{
Step s(m,0x75076a,3);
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
// guest 0x75076d
{
Step s(m,0x75076d,1);
return s.ret(0);
}
}
Transfer fn_750770(Machine& m,u32 pc){
switch(pc){
case 0x750770:goto L750770;
default: throw Fault{Stop::unknown_pc,pc};
}
L750770:
// guest 0x750770
{
Step s(m,0x750770,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x750775
{
Step s(m,0x750775,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x750777
{
Step s(m,0x750777,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x75077a
{
Step s(m,0x75077a,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x750781
{
Step s(m,0x750781,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0xffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x750786
{
Step s(m,0x750786,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x750789
{
Step s(m,0x750789,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(0,4,zext(t3,8,32));
s.retire();
}
// guest 0x750791
{
Step s(m,0x750791,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x750794
{
Step s(m,0x750794,8);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee70u,t0,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t4=s.load(t1,1);
[[maybe_unused]] const Word t5=bit_and(t4,0x4u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75079c
{
Step s(m,0x75079c,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee68u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7507a3
{
Step s(m,0x7507a3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7507ad;
}
// guest 0x7507a5
{
Step s(m,0x7507a5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x7u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7507a9
{
Step s(m,0x7507a9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7507ab
{
Step s(m,0x7507ab,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7507b0;
}
L7507ad:
// guest 0x7507ad
{
Step s(m,0x7507ad,2);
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
// guest 0x7507af
{
Step s(m,0x7507af,1);
return s.ret(0);
}
L7507b0:
// guest 0x7507b0
{
Step s(m,0x7507b0,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7507b5
{
Step s(m,0x7507b5,1);
return s.ret(0);
}
}
Transfer fn_751140(Machine& m,u32 pc){
switch(pc){
case 0x751140:goto L751140;
default: throw Fault{Stop::unknown_pc,pc};
}
L751140:
// guest 0x751140
{
Step s(m,0x751140,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x751145
{
Step s(m,0x751145,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x751147
{
Step s(m,0x751147,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x75114a
{
Step s(m,0x75114a,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x751151
{
Step s(m,0x751151,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x751154
{
Step s(m,0x751154,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x751156
{
Step s(m,0x751156,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0xffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75115c
{
Step s(m,0x75115c,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(4,4,zext(t3,8,32));
s.retire();
}
// guest 0x751164
{
Step s(m,0x751164,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x751167
{
Step s(m,0x751167,8);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee6au,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,4,zext(t2,16,32));
s.retire();
}
// guest 0x75116f
{
Step s(m,0x75116f,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x8000u,32));
s.set_flag(516,((t0^0x8000u^(t0-0x8000u))>>4)&1);
s.set_flag(523,sborrow(t0,0x8000u,32));
[[maybe_unused]] const Word t3=sub(t0,0x8000u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x751175
{
Step s(m,0x751175,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75117d;
}
// guest 0x751177
{
Step s(m,0x751177,6);
s.set_flag(512,less(s.reg(4,4),0x10000u,32));
s.set_flag(516,((s.reg(4,4)^0x10000u^(s.reg(4,4)-0x10000u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x10000u,32));
s.put(4,4,sub(s.reg(4,4),0x10000u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L75117d:
// guest 0x75117d
{
Step s(m,0x75117d,2);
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
// guest 0x75117f
{
Step s(m,0x75117f,1);
return s.ret(0);
}
}
Transfer fn_751180(Machine& m,u32 pc){
switch(pc){
case 0x751180:goto L751180;
default: throw Fault{Stop::unknown_pc,pc};
}
L751180:
// guest 0x751180
{
Step s(m,0x751180,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(0,4,zext(t1,16,32));
s.retire();
}
// guest 0x751185
{
Step s(m,0x751185,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x751187
{
Step s(m,0x751187,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x75118a
{
Step s(m,0x75118a,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xa2f0f0u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x751191
{
Step s(m,0x751191,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0xffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x751196
{
Step s(m,0x751196,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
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
// guest 0x751199
{
Step s(m,0x751199,8);
[[maybe_unused]] const Word t0=add(0xa301f0u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(0,4,zext(t3,8,32));
s.retire();
}
// guest 0x7511a1
{
Step s(m,0x7511a1,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x7511a4
{
Step s(m,0x7511a4,8);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(0x8dee70u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(0,4,zext(t2,8,32));
s.retire();
}
// guest 0x7511ac
{
Step s(m,0x7511ac,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7511af
{
Step s(m,0x7511af,1);
return s.ret(0);
}
}
Transfer fn_7511b0(Machine& m,u32 pc){
switch(pc){
case 0x7511b0:goto L7511b0;
case 0x7511b7:goto L7511b7;
case 0x7511cd:goto L7511cd;
case 0x7511eb:goto L7511eb;
default: throw Fault{Stop::unknown_pc,pc};
}
L7511b0:
// guest 0x7511b0
{
Step s(m,0x7511b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511b1
{
Step s(m,0x7511b1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511b2
{
Step s(m,0x7511b2,5);
return s.call(0x7511b0,0x716880,0x7511b7);
}
L7511b7:
// guest 0x7511b7
{
Step s(m,0x7511b7,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x7511b9
{
Step s(m,0x7511b9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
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
// guest 0x7511bc
{
Step s(m,0x7511bc,5);
s.put(24,4,0x8a6994u);
s.retire();
}
// guest 0x7511c1
{
Step s(m,0x7511c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7511c8;
}
// guest 0x7511c3
{
Step s(m,0x7511c3,5);
s.put(24,4,0x8a698fu);
s.retire();
}
L7511c8:
// guest 0x7511c8
{
Step s(m,0x7511c8,5);
return s.call(0x7511b0,0x716890,0x7511cd);
}
L7511cd:
// guest 0x7511cd
{
Step s(m,0x7511cd,5);
[[maybe_unused]] const Word t0=0x8df5c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511d2
{
Step s(m,0x7511d2,5);
[[maybe_unused]] const Word t0=0x8df5bcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511d7
{
Step s(m,0x7511d7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511d8
{
Step s(m,0x7511d8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511d9
{
Step s(m,0x7511d9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511da
{
Step s(m,0x7511da,5);
[[maybe_unused]] const Word t0=0x8df5a8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511df
{
Step s(m,0x7511df,2);
[[maybe_unused]] const Word t0=0x32u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511e1
{
Step s(m,0x7511e1,5);
[[maybe_unused]] const Word t0=0xa6e494u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7511e6
{
Step s(m,0x7511e6,5);
return s.call(0x7511b0,0x724fe0,0x7511eb);
}
L7511eb:
// guest 0x7511eb
{
Step s(m,0x7511eb,3);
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
// guest 0x7511ee
{
Step s(m,0x7511ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7511ef
{
Step s(m,0x7511ef,5);
s.put(0,4,0xa6e494u);
s.retire();
}
// guest 0x7511f4
{
Step s(m,0x7511f4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7511f5
{
Step s(m,0x7511f5,1);
return s.ret(0);
}
}
Transfer fn_751200(Machine& m,u32 pc){
switch(pc){
case 0x751200:goto L751200;
default: throw Fault{Stop::unknown_pc,pc};
}
L751200:
// guest 0x751200
{
Step s(m,0x751200,5);
s.put(0,4,0x8d8e9cu);
s.retire();
}
// guest 0x751205
{
Step s(m,0x751205,1);
return s.ret(0);
}
}
Transfer fn_751210(Machine& m,u32 pc){
switch(pc){
case 0x751210:goto L751210;
default: throw Fault{Stop::unknown_pc,pc};
}
L751210:
// guest 0x751210
{
Step s(m,0x751210,5);
s.put(0,4,0x8df5d4u);
s.retire();
}
// guest 0x751215
{
Step s(m,0x751215,1);
return s.ret(0);
}
}
Transfer fn_751220(Machine& m,u32 pc){
switch(pc){
case 0x751220:goto L751220;
default: throw Fault{Stop::unknown_pc,pc};
}
L751220:
// guest 0x751220
{
Step s(m,0x751220,5);
s.put(0,4,0xa34cf0u);
s.retire();
}
// guest 0x751225
{
Step s(m,0x751225,1);
return s.ret(0);
}
}
Transfer fn_751360(Machine& m,u32 pc){
switch(pc){
case 0x751360:goto L751360;
case 0x751379:goto L751379;
case 0x751394:goto L751394;
case 0x7513ab:goto L7513ab;
case 0x7513b4:goto L7513b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L751360:
// guest 0x751360
{
Step s(m,0x751360,2);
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
// guest 0x751362
{
Step s(m,0x751362,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75137f;
}
// guest 0x751364
{
Step s(m,0x751364,3);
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
// guest 0x751367
{
Step s(m,0x751367,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75137f;
}
// guest 0x751369
{
Step s(m,0x751369,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x75136e
{
Step s(m,0x75136e,5);
[[maybe_unused]] const Word t0=0x8df684u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751373
{
Step s(m,0x751373,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751374
{
Step s(m,0x751374,5);
return s.call(0x751360,0x6e0f80,0x751379);
}
L751379:
// guest 0x751379
{
Step s(m,0x751379,3);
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
L75137c:
// guest 0x75137c
{
Step s(m,0x75137c,2);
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
// guest 0x75137e
{
Step s(m,0x75137e,1);
return s.ret(0);
}
L75137f:
// guest 0x75137f
{
Step s(m,0x75137f,2);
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
// guest 0x751381
{
Step s(m,0x751381,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75139a;
}
// guest 0x751383
{
Step s(m,0x751383,6);
s.put(4,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x751389
{
Step s(m,0x751389,5);
[[maybe_unused]] const Word t0=0x8df664u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75138e
{
Step s(m,0x75138e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75138f
{
Step s(m,0x75138f,5);
return s.call(0x751360,0x6e0f80,0x751394);
}
L751394:
// guest 0x751394
{
Step s(m,0x751394,3);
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
// guest 0x751397
{
Step s(m,0x751397,2);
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
// guest 0x751399
{
Step s(m,0x751399,1);
return s.ret(0);
}
L75139a:
// guest 0x75139a
{
Step s(m,0x75139a,6);
s.put(8,4,s.load(0xa34f98u,4));
s.retire();
}
// guest 0x7513a0
{
Step s(m,0x7513a0,5);
[[maybe_unused]] const Word t0=0xa34f88u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513a5
{
Step s(m,0x7513a5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513a6
{
Step s(m,0x7513a6,5);
return s.call(0x751360,0x723860,0x7513ab);
}
L7513ab:
// guest 0x7513ab
{
Step s(m,0x7513ab,3);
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
// guest 0x7513ae
{
Step s(m,0x7513ae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513af
{
Step s(m,0x7513af,5);
return s.call(0x751360,0x6ddd30,0x7513b4);
}
L7513b4:
// guest 0x7513b4
{
Step s(m,0x7513b4,3);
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
// guest 0x7513b7
{
Step s(m,0x7513b7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7513b9
{
Step s(m,0x7513b9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75137c;
}
// guest 0x7513bb
{
Step s(m,0x7513bb,2);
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
// guest 0x7513bd
{
Step s(m,0x7513bd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7513c2;
}
// guest 0x7513bf
{
Step s(m,0x7513bf,3);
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
L7513c2:
// guest 0x7513c2
{
Step s(m,0x7513c2,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7513c6
{
Step s(m,0x7513c6,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7513ca
{
Step s(m,0x7513ca,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513cd
{
Step s(m,0x7513cd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513d0
{
Step s(m,0x7513d0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513d3
{
Step s(m,0x7513d3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513d6
{
Step s(m,0x7513d6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513d9
{
Step s(m,0x7513d9,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7513e0
{
Step s(m,0x7513e0,1);
return s.ret(0);
}
}
Transfer fn_7513f0(Machine& m,u32 pc){
switch(pc){
case 0x7513f0:goto L7513f0;
case 0x75140d:goto L75140d;
case 0x751450:goto L751450;
default: throw Fault{Stop::unknown_pc,pc};
}
L7513f0:
// guest 0x7513f0
{
Step s(m,0x7513f0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513f1
{
Step s(m,0x7513f1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513f2
{
Step s(m,0x7513f2,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x7513f4
{
Step s(m,0x7513f4,2);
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
// guest 0x7513f6
{
Step s(m,0x7513f6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7513f7
{
Step s(m,0x7513f7,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x7513f9
{
Step s(m,0x7513f9,2);
s.put(28,4,s.reg(8,4));
s.retire();
}
// guest 0x7513fb
{
Step s(m,0x7513fb,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L751416;
}
// guest 0x7513fd
{
Step s(m,0x7513fd,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x751402
{
Step s(m,0x751402,5);
[[maybe_unused]] const Word t0=0x8df664u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751407
{
Step s(m,0x751407,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751408
{
Step s(m,0x751408,5);
return s.call(0x7513f0,0x6e0f80,0x75140d);
}
L75140d:
// guest 0x75140d
{
Step s(m,0x75140d,3);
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
// guest 0x751410
{
Step s(m,0x751410,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x751411
{
Step s(m,0x751411,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x751412
{
Step s(m,0x751412,2);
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
// guest 0x751414
{
Step s(m,0x751414,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x751415
{
Step s(m,0x751415,1);
return s.ret(0);
}
L751416:
// guest 0x751416
{
Step s(m,0x751416,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa34f88u,32));
s.set_flag(516,((t2^0xa34f88u^(t2-0xa34f88u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa34f88u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa34f88u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x75141d
{
Step s(m,0x75141d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L751444;
}
// guest 0x75141f
{
Step s(m,0x75141f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x751422
{
Step s(m,0x751422,2);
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
// guest 0x751424
{
Step s(m,0x751424,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L751444;
}
// guest 0x751426
{
Step s(m,0x751426,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x751429
{
Step s(m,0x751429,3);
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
// guest 0x75142c
{
Step s(m,0x75142c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75143f;
}
// guest 0x75142e
{
Step s(m,0x75142e,2);
s.set_flag(512,less(s.reg(0,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(12,4)^(s.reg(0,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(12,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x751430
{
Step s(m,0x751430,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L751434;
}
// guest 0x751432
{
Step s(m,0x751432,2);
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
L751434:
// guest 0x751434
{
Step s(m,0x751434,3);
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
// guest 0x751437
{
Step s(m,0x751437,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75143d;
}
// guest 0x751439
{
Step s(m,0x751439,2);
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
// guest 0x75143b
{
Step s(m,0x75143b,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75143f;
}
L75143d:
// guest 0x75143d
{
Step s(m,0x75143d,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L75143f:
// guest 0x75143f
{
Step s(m,0x75143f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(s.reg(12,4),t1,32));
s.set_flag(516,((s.reg(12,4)^t1^(s.reg(12,4)+t1))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),t1,32));
s.put(12,4,add(s.reg(12,4),t1,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x751442
{
Step s(m,0x751442,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
L751444:
// guest 0x751444
{
Step s(m,0x751444,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x751448
{
Step s(m,0x751448,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751449
{
Step s(m,0x751449,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75144b
{
Step s(m,0x75144b,5);
return s.call(0x7513f0,0x751360,0x751450);
}
L751450:
// guest 0x751450
{
Step s(m,0x751450,3);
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
// guest 0x751453
{
Step s(m,0x751453,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x751454
{
Step s(m,0x751454,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x751455
{
Step s(m,0x751455,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x751456
{
Step s(m,0x751456,1);
return s.ret(0);
}
}
Transfer fn_751460(Machine& m,u32 pc){
switch(pc){
case 0x751460:goto L751460;
case 0x751488:goto L751488;
case 0x75149d:goto L75149d;
default: throw Fault{Stop::unknown_pc,pc};
}
L751460:
// guest 0x751460
{
Step s(m,0x751460,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x751464
{
Step s(m,0x751464,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x751467
{
Step s(m,0x751467,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75146a
{
Step s(m,0x75146a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75146c
{
Step s(m,0x75146c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75148c;
}
// guest 0x75146e
{
Step s(m,0x75146e,3);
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
// guest 0x751471
{
Step s(m,0x751471,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75148c;
}
// guest 0x751473
{
Step s(m,0x751473,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x751477
{
Step s(m,0x751477,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75148c;
}
// guest 0x751479
{
Step s(m,0x751479,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75147d
{
Step s(m,0x75147d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x751481
{
Step s(m,0x751481,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751483
{
Step s(m,0x751483,5);
return s.call(0x751460,0x7513f0,0x751488);
}
L751488:
// guest 0x751488
{
Step s(m,0x751488,3);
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
// guest 0x75148b
{
Step s(m,0x75148b,1);
return s.ret(0);
}
L75148c:
// guest 0x75148c
{
Step s(m,0x75148c,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x751492
{
Step s(m,0x751492,5);
[[maybe_unused]] const Word t0=0x8df6a4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751497
{
Step s(m,0x751497,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751498
{
Step s(m,0x751498,5);
return s.call(0x751460,0x6e0f80,0x75149d);
}
L75149d:
// guest 0x75149d
{
Step s(m,0x75149d,3);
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
// guest 0x7514a0
{
Step s(m,0x7514a0,2);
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
// guest 0x7514a2
{
Step s(m,0x7514a2,1);
return s.ret(0);
}
}
Transfer fn_7514b0(Machine& m,u32 pc){
switch(pc){
case 0x7514b0:goto L7514b0;
case 0x7514ce:goto L7514ce;
case 0x7514e6:goto L7514e6;
case 0x7514ef:goto L7514ef;
default: throw Fault{Stop::unknown_pc,pc};
}
L7514b0:
// guest 0x7514b0
{
Step s(m,0x7514b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514b1
{
Step s(m,0x7514b1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7514b5
{
Step s(m,0x7514b5,2);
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
// guest 0x7514b7
{
Step s(m,0x7514b7,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7514d5;
}
// guest 0x7514b9
{
Step s(m,0x7514b9,3);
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
// guest 0x7514bc
{
Step s(m,0x7514bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7514d5;
}
// guest 0x7514be
{
Step s(m,0x7514be,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x7514c3
{
Step s(m,0x7514c3,5);
[[maybe_unused]] const Word t0=0x8df684u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514c8
{
Step s(m,0x7514c8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514c9
{
Step s(m,0x7514c9,5);
return s.call(0x7514b0,0x6e0f80,0x7514ce);
}
L7514ce:
// guest 0x7514ce
{
Step s(m,0x7514ce,3);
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
L7514d1:
// guest 0x7514d1
{
Step s(m,0x7514d1,2);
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
// guest 0x7514d3
{
Step s(m,0x7514d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7514d4
{
Step s(m,0x7514d4,1);
return s.ret(0);
}
L7514d5:
// guest 0x7514d5
{
Step s(m,0x7514d5,6);
s.put(4,4,s.load(0xa34f98u,4));
s.retire();
}
// guest 0x7514db
{
Step s(m,0x7514db,5);
[[maybe_unused]] const Word t0=0xa34f88u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514e0
{
Step s(m,0x7514e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514e1
{
Step s(m,0x7514e1,5);
return s.call(0x7514b0,0x723860,0x7514e6);
}
L7514e6:
// guest 0x7514e6
{
Step s(m,0x7514e6,3);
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
// guest 0x7514e9
{
Step s(m,0x7514e9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7514ea
{
Step s(m,0x7514ea,5);
return s.call(0x7514b0,0x6ddd30,0x7514ef);
}
L7514ef:
// guest 0x7514ef
{
Step s(m,0x7514ef,3);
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
// guest 0x7514f2
{
Step s(m,0x7514f2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7514f4
{
Step s(m,0x7514f4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7514d1;
}
// guest 0x7514f6
{
Step s(m,0x7514f6,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7514fa
{
Step s(m,0x7514fa,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7514fd
{
Step s(m,0x7514fd,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x751504
{
Step s(m,0x751504,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x751507
{
Step s(m,0x751507,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75150e
{
Step s(m,0x75150e,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x751515
{
Step s(m,0x751515,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75151c
{
Step s(m,0x75151c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75151d
{
Step s(m,0x75151d,1);
return s.ret(0);
}
}
Transfer fn_751520(Machine& m,u32 pc){
switch(pc){
case 0x751520:goto L751520;
case 0x751542:goto L751542;
case 0x75156c:goto L75156c;
case 0x751586:goto L751586;
default: throw Fault{Stop::unknown_pc,pc};
}
L751520:
// guest 0x751520
{
Step s(m,0x751520,3);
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
// guest 0x751523
{
Step s(m,0x751523,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x751527
{
Step s(m,0x751527,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751528
{
Step s(m,0x751528,5);
[[maybe_unused]] const Word t0=0x8df6c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75152d
{
Step s(m,0x75152d,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x751535
{
Step s(m,0x751535,8);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75153d
{
Step s(m,0x75153d,5);
return s.call(0x751520,0x6e5c00,0x751542);
}
L751542:
// guest 0x751542
{
Step s(m,0x751542,3);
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
// guest 0x751545
{
Step s(m,0x751545,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x751547
{
Step s(m,0x751547,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75154f;
}
L751549:
// guest 0x751549
{
Step s(m,0x751549,2);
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
// guest 0x75154b
{
Step s(m,0x75154b,3);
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
// guest 0x75154e
{
Step s(m,0x75154e,1);
return s.ret(0);
}
L75154f:
// guest 0x75154f
{
Step s(m,0x75154f,3);
s.put(4,4,s.reg(16,4));
s.retire();
}
// guest 0x751552
{
Step s(m,0x751552,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751553
{
Step s(m,0x751553,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x751557
{
Step s(m,0x751557,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75155b
{
Step s(m,0x75155b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75155c
{
Step s(m,0x75155c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x751560
{
Step s(m,0x751560,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751561
{
Step s(m,0x751561,5);
[[maybe_unused]] const Word t0=0x8df6bcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751566
{
Step s(m,0x751566,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751567
{
Step s(m,0x751567,5);
return s.call(0x751520,0x6e7c80,0x75156c);
}
L75156c:
// guest 0x75156c
{
Step s(m,0x75156c,3);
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
// guest 0x75156f
{
Step s(m,0x75156f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x751571
{
Step s(m,0x751571,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L751549;
}
// guest 0x751573
{
Step s(m,0x751573,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x751576
{
Step s(m,0x751576,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75157a
{
Step s(m,0x75157a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75157e
{
Step s(m,0x75157e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75157f
{
Step s(m,0x75157f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751580
{
Step s(m,0x751580,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x751581
{
Step s(m,0x751581,5);
return s.call(0x751520,0x751460,0x751586);
}
L751586:
// guest 0x751586
{
Step s(m,0x751586,3);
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
// guest 0x751589
{
Step s(m,0x751589,3);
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
// guest 0x75158c
{
Step s(m,0x75158c,1);
return s.ret(0);
}
}
Transfer fn_752ca0(Machine& m,u32 pc){
switch(pc){
case 0x752ca0:goto L752ca0;
case 0x752cc1:goto L752cc1;
case 0x752d3d:goto L752d3d;
case 0x752d99:goto L752d99;
case 0x752da7:goto L752da7;
default: throw Fault{Stop::unknown_pc,pc};
}
L752ca0:
// guest 0x752ca0
{
Step s(m,0x752ca0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752ca1
{
Step s(m,0x752ca1,5);
s.put(0,4,s.load(0xa6e4c8u,4));
s.retire();
}
// guest 0x752ca6
{
Step s(m,0x752ca6,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752ca7
{
Step s(m,0x752ca7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752ca8
{
Step s(m,0x752ca8,2);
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
// guest 0x752caa
{
Step s(m,0x752caa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752cab
{
Step s(m,0x752cab,2);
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
// guest 0x752cad
{
Step s(m,0x752cad,2);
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
// guest 0x752caf
{
Step s(m,0x752caf,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x752cb1
{
Step s(m,0x752cb1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x752cb5
{
Step s(m,0x752cb5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752cd4;
}
// guest 0x752cb7
{
Step s(m,0x752cb7,5);
[[maybe_unused]] const Word t0=0x8da8f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752cbc
{
Step s(m,0x752cbc,5);
return s.call(0x752ca0,0x6f1a70,0x752cc1);
}
L752cc1:
// guest 0x752cc1
{
Step s(m,0x752cc1,3);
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
// guest 0x752cc4
{
Step s(m,0x752cc4,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x752cc6
{
Step s(m,0x752cc6,5);
s.store(0xa6e4c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x752ccb
{
Step s(m,0x752ccb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752cd4;
}
// guest 0x752ccd
{
Step s(m,0x752ccd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752cce
{
Step s(m,0x752cce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x752ccf
{
Step s(m,0x752ccf,2);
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
// guest 0x752cd1
{
Step s(m,0x752cd1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752cd2
{
Step s(m,0x752cd2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x752cd3
{
Step s(m,0x752cd3,1);
return s.ret(0);
}
L752cd4:
// guest 0x752cd4
{
Step s(m,0x752cd4,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752cd8
{
Step s(m,0x752cd8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x752cda
{
Step s(m,0x752cda,3);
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
// guest 0x752cdd
{
Step s(m,0x752cdd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752cee;
}
// guest 0x752cdf
{
Step s(m,0x752cdf,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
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
// guest 0x752ce2
{
Step s(m,0x752ce2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752cee;
}
// guest 0x752ce4
{
Step s(m,0x752ce4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752ce5
{
Step s(m,0x752ce5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x752ce6
{
Step s(m,0x752ce6,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x752ceb
{
Step s(m,0x752ceb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752cec
{
Step s(m,0x752cec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x752ced
{
Step s(m,0x752ced,1);
return s.ret(0);
}
L752cee:
// guest 0x752cee
{
Step s(m,0x752cee,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752cef
{
Step s(m,0x752cef,1);
s.retire();
}
L752cf0:
// guest 0x752cf0
{
Step s(m,0x752cf0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x752cf4
{
Step s(m,0x752cf4,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752cf7
{
Step s(m,0x752cf7,2);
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
// guest 0x752cf9
{
Step s(m,0x752cf9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752cff;
}
// guest 0x752cfb
{
Step s(m,0x752cfb,2);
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
// guest 0x752cfd
{
Step s(m,0x752cfd,2);
s.retire();
goto L752d01;
}
L752cff:
// guest 0x752cff
{
Step s(m,0x752cff,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
L752d01:
// guest 0x752d01
{
Step s(m,0x752d01,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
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
// guest 0x752d03
{
Step s(m,0x752d03,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L752db2;
}
// guest 0x752d09
{
Step s(m,0x752d09,2);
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
// guest 0x752d0b
{
Step s(m,0x752d0b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(24,4,t3);
s.retire();
}
// guest 0x752d0f
{
Step s(m,0x752d0f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752d1a;
}
// guest 0x752d11
{
Step s(m,0x752d11,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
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
// guest 0x752d14
{
Step s(m,0x752d14,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L752db2;
}
L752d1a:
// guest 0x752d1a
{
Step s(m,0x752d1a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x752d1c
{
Step s(m,0x752d1c,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x11u,32));
s.set_flag(516,((t0^0x11u^(t0-0x11u))>>4)&1);
s.set_flag(523,sborrow(t0,0x11u,32));
[[maybe_unused]] const Word t3=sub(t0,0x11u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x752d1f
{
Step s(m,0x752d1f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x752d22
{
Step s(m,0x752d22,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d58;
}
// guest 0x752d24
{
Step s(m,0x752d24,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x752d27
{
Step s(m,0x752d27,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d7c;
}
// guest 0x752d29
{
Step s(m,0x752d29,2);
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
// guest 0x752d2b
{
Step s(m,0x752d2b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d88;
}
// guest 0x752d2d
{
Step s(m,0x752d2d,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752d31
{
Step s(m,0x752d31,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752d35
{
Step s(m,0x752d35,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752d36
{
Step s(m,0x752d36,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752d37
{
Step s(m,0x752d37,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752d38
{
Step s(m,0x752d38,5);
return s.call(0x752ca0,0x752b30,0x752d3d);
}
L752d3d:
// guest 0x752d3d
{
Step s(m,0x752d3d,3);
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
// guest 0x752d40
{
Step s(m,0x752d40,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x752d42
{
Step s(m,0x752d42,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752daa;
}
// guest 0x752d44
{
Step s(m,0x752d44,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752d48
{
Step s(m,0x752d48,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x752d4b
{
Step s(m,0x752d4b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x752d4e
{
Step s(m,0x752d4e,5);
s.put(0,4,s.load(0xa6e4c8u,4));
s.retire();
}
// guest 0x752d53
{
Step s(m,0x752d53,3);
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
// guest 0x752d56
{
Step s(m,0x752d56,2);
s.retire();
goto L752cf0;
}
L752d58:
// guest 0x752d58
{
Step s(m,0x752d58,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x14u,32));
s.set_flag(516,((t0^0x14u^(t0-0x14u))>>4)&1);
s.set_flag(523,sborrow(t0,0x14u,32));
[[maybe_unused]] const Word t3=sub(t0,0x14u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x752d5b
{
Step s(m,0x752d5b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d7c;
}
// guest 0x752d5d
{
Step s(m,0x752d5d,5);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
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
// guest 0x752d62
{
Step s(m,0x752d62,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d7c;
}
// guest 0x752d64
{
Step s(m,0x752d64,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752d67
{
Step s(m,0x752d67,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xeu,32));
s.set_flag(516,((t1^0xeu^(t1-0xeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xeu,32));
[[maybe_unused]] const Word t4=sub(t1,0xeu,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x752d6a
{
Step s(m,0x752d6a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752d7c;
}
// guest 0x752d6c
{
Step s(m,0x752d6c,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x752d74
{
Step s(m,0x752d74,3);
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
// guest 0x752d77
{
Step s(m,0x752d77,5);
s.retire();
goto L752cf0;
}
L752d7c:
// guest 0x752d7c
{
Step s(m,0x752d7c,5);
s.put(28,4,0x1u);
s.retire();
}
// guest 0x752d81
{
Step s(m,0x752d81,2);
s.set_flag(512,carry(s.reg(12,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(28,4)^(s.reg(12,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),s.reg(28,4),32));
s.put(12,4,add(s.reg(12,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x752d83
{
Step s(m,0x752d83,5);
s.retire();
goto L752cf0;
}
L752d88:
// guest 0x752d88
{
Step s(m,0x752d88,6);
s.put(8,4,s.load(0xa178f4u,4));
s.retire();
}
// guest 0x752d8e
{
Step s(m,0x752d8e,5);
[[maybe_unused]] const Word t0=0x8da8b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752d93
{
Step s(m,0x752d93,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752d94
{
Step s(m,0x752d94,5);
return s.call(0x752ca0,0x6e0f80,0x752d99);
}
L752d99:
// guest 0x752d99
{
Step s(m,0x752d99,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752d9c
{
Step s(m,0x752d9c,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752da0
{
Step s(m,0x752da0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752da1
{
Step s(m,0x752da1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752da2
{
Step s(m,0x752da2,5);
return s.call(0x752ca0,0x6e1de0,0x752da7);
}
L752da7:
// guest 0x752da7
{
Step s(m,0x752da7,3);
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
L752daa:
// guest 0x752daa
{
Step s(m,0x752daa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752dab
{
Step s(m,0x752dab,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752dac
{
Step s(m,0x752dac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x752dad
{
Step s(m,0x752dad,2);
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
// guest 0x752daf
{
Step s(m,0x752daf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752db0
{
Step s(m,0x752db0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x752db1
{
Step s(m,0x752db1,1);
return s.ret(0);
}
L752db2:
// guest 0x752db2
{
Step s(m,0x752db2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752db3
{
Step s(m,0x752db3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752db4
{
Step s(m,0x752db4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x752db5
{
Step s(m,0x752db5,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x752dba
{
Step s(m,0x752dba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752dbb
{
Step s(m,0x752dbb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x752dbc
{
Step s(m,0x752dbc,1);
return s.ret(0);
}
}
Transfer fn_752dc0(Machine& m,u32 pc){
switch(pc){
case 0x752dc0:goto L752dc0;
case 0x752dc8:goto L752dc8;
case 0x752dd6:goto L752dd6;
case 0x752df7:goto L752df7;
case 0x752e04:goto L752e04;
default: throw Fault{Stop::unknown_pc,pc};
}
L752dc0:
// guest 0x752dc0
{
Step s(m,0x752dc0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752dc1
{
Step s(m,0x752dc1,2);
[[maybe_unused]] const Word t0=0x8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752dc3
{
Step s(m,0x752dc3,5);
return s.call(0x752dc0,0x723860,0x752dc8);
}
L752dc8:
// guest 0x752dc8
{
Step s(m,0x752dc8,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x752dca
{
Step s(m,0x752dca,3);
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
// guest 0x752dcd
{
Step s(m,0x752dcd,2);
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
// guest 0x752dcf
{
Step s(m,0x752dcf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752dda;
}
// guest 0x752dd1
{
Step s(m,0x752dd1,5);
return s.call(0x752dc0,0x6e1210,0x752dd6);
}
L752dd6:
// guest 0x752dd6
{
Step s(m,0x752dd6,2);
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
// guest 0x752dd8
{
Step s(m,0x752dd8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752dd9
{
Step s(m,0x752dd9,1);
return s.ret(0);
}
L752dda:
// guest 0x752dda
{
Step s(m,0x752dda,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752dde
{
Step s(m,0x752dde,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752de2
{
Step s(m,0x752de2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752de3
{
Step s(m,0x752de3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752de4
{
Step s(m,0x752de4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752de5
{
Step s(m,0x752de5,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x752deb
{
Step s(m,0x752deb,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x752df2
{
Step s(m,0x752df2,5);
return s.call(0x752dc0,0x752ca0,0x752df7);
}
L752df7:
// guest 0x752df7
{
Step s(m,0x752df7,3);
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
// guest 0x752dfa
{
Step s(m,0x752dfa,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x752dfc
{
Step s(m,0x752dfc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752e0b;
}
// guest 0x752dfe
{
Step s(m,0x752dfe,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752dff
{
Step s(m,0x752dff,5);
return s.call(0x752dc0,0x7239c0,0x752e04);
}
L752e04:
// guest 0x752e04
{
Step s(m,0x752e04,3);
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
// guest 0x752e07
{
Step s(m,0x752e07,2);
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
// guest 0x752e09
{
Step s(m,0x752e09,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752e0a
{
Step s(m,0x752e0a,1);
return s.ret(0);
}
L752e0b:
// guest 0x752e0b
{
Step s(m,0x752e0b,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x752e0d
{
Step s(m,0x752e0d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752e0e
{
Step s(m,0x752e0e,1);
return s.ret(0);
}
}
Transfer fn_752e10(Machine& m,u32 pc){
switch(pc){
case 0x752e10:goto L752e10;
default: throw Fault{Stop::unknown_pc,pc};
}
L752e10:
// guest 0x752e10
{
Step s(m,0x752e10,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752e14
{
Step s(m,0x752e14,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x752e18
{
Step s(m,0x752e18,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x752e1b
{
Step s(m,0x752e1b,7);
[[maybe_unused]] const Word t0=add(0xfffffd00u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x752e22
{
Step s(m,0x752e22,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x752e25
{
Step s(m,0x752e25,1);
return s.ret(0);
}
}
Transfer fn_752e30(Machine& m,u32 pc){
switch(pc){
case 0x752e30:goto L752e30;
case 0x752e61:goto L752e61;
case 0x752e77:goto L752e77;
case 0x752e85:goto L752e85;
case 0x752e94:goto L752e94;
default: throw Fault{Stop::unknown_pc,pc};
}
L752e30:
// guest 0x752e30
{
Step s(m,0x752e30,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e31
{
Step s(m,0x752e31,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x752e35
{
Step s(m,0x752e35,2);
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
// guest 0x752e37
{
Step s(m,0x752e37,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e38
{
Step s(m,0x752e38,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752e66;
}
// guest 0x752e3a
{
Step s(m,0x752e3a,2);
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
// guest 0x752e3c
{
Step s(m,0x752e3c,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xffffffffu,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x752e3f
{
Step s(m,0x752e3f,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(28,4,t1);
s.retire();
}
// guest 0x752e46
{
Step s(m,0x752e46,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L752e5c;
}
// guest 0x752e48
{
Step s(m,0x752e48,6);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.set_flag(512,less(t0,0x80000000u,32));
s.set_flag(516,((t0^0x80000000u^(t0-0x80000000u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80000000u,32));
[[maybe_unused]] const Word t3=sub(t0,0x80000000u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x752e4e
{
Step s(m,0x752e4e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L752e5c;
}
// guest 0x752e50
{
Step s(m,0x752e50,5);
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
// guest 0x752e55
{
Step s(m,0x752e55,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L752e5c;
}
// guest 0x752e57
{
Step s(m,0x752e57,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0xfffffff7u,32));
s.set_flag(516,((t0^0xfffffff7u^(t0-0xfffffff7u))>>4)&1);
s.set_flag(523,sborrow(t0,0xfffffff7u,32));
[[maybe_unused]] const Word t3=sub(t0,0xfffffff7u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x752e5a
{
Step s(m,0x752e5a,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752e68;
}
L752e5c:
// guest 0x752e5c
{
Step s(m,0x752e5c,5);
return s.call(0x752e30,0x6e1210,0x752e61);
}
L752e61:
// guest 0x752e61
{
Step s(m,0x752e61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752e62
{
Step s(m,0x752e62,2);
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
// guest 0x752e64
{
Step s(m,0x752e64,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752e65
{
Step s(m,0x752e65,1);
return s.ret(0);
}
L752e66:
// guest 0x752e66
{
Step s(m,0x752e66,2);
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
L752e68:
// guest 0x752e68
{
Step s(m,0x752e68,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x752e6c
{
Step s(m,0x752e6c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e6d
{
Step s(m,0x752e6d,3);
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
// guest 0x752e70
{
Step s(m,0x752e70,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e71
{
Step s(m,0x752e71,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e72
{
Step s(m,0x752e72,5);
return s.call(0x752e30,0x740dc0,0x752e77);
}
L752e77:
// guest 0x752e77
{
Step s(m,0x752e77,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x752e79
{
Step s(m,0x752e79,3);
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
// guest 0x752e7c
{
Step s(m,0x752e7c,2);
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
// guest 0x752e7e
{
Step s(m,0x752e7e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L752e8b;
}
// guest 0x752e80
{
Step s(m,0x752e80,5);
return s.call(0x752e30,0x6e1210,0x752e85);
}
L752e85:
// guest 0x752e85
{
Step s(m,0x752e85,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752e86
{
Step s(m,0x752e86,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752e87
{
Step s(m,0x752e87,2);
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
// guest 0x752e89
{
Step s(m,0x752e89,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752e8a
{
Step s(m,0x752e8a,1);
return s.ret(0);
}
L752e8b:
// guest 0x752e8b
{
Step s(m,0x752e8b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e8c
{
Step s(m,0x752e8c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e8e
{
Step s(m,0x752e8e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x752e8f
{
Step s(m,0x752e8f,5);
return s.call(0x752e30,0x695020,0x752e94);
}
L752e94:
// guest 0x752e94
{
Step s(m,0x752e94,3);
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
// guest 0x752e97
{
Step s(m,0x752e97,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x752e99
{
Step s(m,0x752e99,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x752e9b
{
Step s(m,0x752e9b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x752e9c
{
Step s(m,0x752e9c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x752e9d
{
Step s(m,0x752e9d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x752e9e
{
Step s(m,0x752e9e,1);
return s.ret(0);
}
}
Transfer fn_7540b0(Machine& m,u32 pc){
switch(pc){
case 0x7540b0:goto L7540b0;
case 0x7540cd:goto L7540cd;
default: throw Fault{Stop::unknown_pc,pc};
}
L7540b0:
// guest 0x7540b0
{
Step s(m,0x7540b0,3);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x7540b3
{
Step s(m,0x7540b3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7540b4
{
Step s(m,0x7540b4,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7540b6
{
Step s(m,0x7540b6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7540dc;
}
// guest 0x7540b8
{
Step s(m,0x7540b8,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x7540bc
{
Step s(m,0x7540bc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7540bf
{
Step s(m,0x7540bf,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
// guest 0x7540c1
{
Step s(m,0x7540c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7540d0;
}
// guest 0x7540c3
{
Step s(m,0x7540c3,5);
[[maybe_unused]] const Word t0=0x8dfc5cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7540c8
{
Step s(m,0x7540c8,5);
return s.call(0x7540b0,0x6e86f0,0x7540cd);
}
L7540cd:
// guest 0x7540cd
{
Step s(m,0x7540cd,3);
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
L7540d0:
// guest 0x7540d0
{
Step s(m,0x7540d0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7540d3
{
Step s(m,0x7540d3,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(0,4,sext(t0,8,32));
s.retire();
}
// guest 0x7540d6
{
Step s(m,0x7540d6,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x7540d8
{
Step s(m,0x7540d8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7540dc;
}
// guest 0x7540da
{
Step s(m,0x7540da,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.store(s.reg(24,4),1,t0);
s.retire();
}
L7540dc:
// guest 0x7540dc
{
Step s(m,0x7540dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7540dd
{
Step s(m,0x7540dd,1);
return s.ret(0);
}
}
Transfer fn_7544a0(Machine& m,u32 pc){
switch(pc){
case 0x7544a0:goto L7544a0;
case 0x7544d6:goto L7544d6;
default: throw Fault{Stop::unknown_pc,pc};
}
L7544a0:
// guest 0x7544a0
{
Step s(m,0x7544a0,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1d4u,32);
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
// guest 0x7544a7
{
Step s(m,0x7544a7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7544bc;
}
// guest 0x7544a9
{
Step s(m,0x7544a9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7544ac
{
Step s(m,0x7544ac,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7544af
{
Step s(m,0x7544af,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x12u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7544b6
{
Step s(m,0x7544b6,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7544bb
{
Step s(m,0x7544bb,1);
return s.ret(0);
}
L7544bc:
// guest 0x7544bc
{
Step s(m,0x7544bc,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1d0u,32);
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
// guest 0x7544c3
{
Step s(m,0x7544c3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7544e3;
}
// guest 0x7544c5
{
Step s(m,0x7544c5,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1ccu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7544cb
{
Step s(m,0x7544cb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7544cc
{
Step s(m,0x7544cc,5);
[[maybe_unused]] const Word t0=0x8dfc78u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7544d1
{
Step s(m,0x7544d1,5);
return s.call(0x7544a0,0x716b20,0x7544d6);
}
L7544d6:
// guest 0x7544d6
{
Step s(m,0x7544d6,3);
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
// guest 0x7544d9
{
Step s(m,0x7544d9,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1d0u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
L7544e3:
// guest 0x7544e3
{
Step s(m,0x7544e3,2);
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
// guest 0x7544e5
{
Step s(m,0x7544e5,1);
return s.ret(0);
}
}
Transfer fn_754fa0(Machine& m,u32 pc){
switch(pc){
case 0x754fa0:goto L754fa0;
case 0x754fb5:goto L754fb5;
default: throw Fault{Stop::unknown_pc,pc};
}
L754fa0:
// guest 0x754fa0
{
Step s(m,0x754fa0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x754fa4
{
Step s(m,0x754fa4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x754fa8
{
Step s(m,0x754fa8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x754fa9
{
Step s(m,0x754fa9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x754fad
{
Step s(m,0x754fad,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x754fae
{
Step s(m,0x754fae,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x754fb0
{
Step s(m,0x754fb0,5);
return s.call(0x754fa0,0x7544f0,0x754fb5);
}
L754fb5:
// guest 0x754fb5
{
Step s(m,0x754fb5,3);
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
// guest 0x754fb8
{
Step s(m,0x754fb8,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x370u,32);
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
// guest 0x754fbf
{
Step s(m,0x754fbf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L754fcd;
}
// guest 0x754fc1
{
Step s(m,0x754fc1,5);
s.put(0,4,0x34u);
s.retire();
}
// guest 0x754fc6
{
Step s(m,0x754fc6,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x16u;
s.store(t0,4,t1);
s.retire();
}
L754fcd:
// guest 0x754fcd
{
Step s(m,0x754fcd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x754fce
{
Step s(m,0x754fce,1);
return s.ret(0);
}
}
Transfer fn_755100(Machine& m,u32 pc){
switch(pc){
case 0x755100:goto L755100;
case 0x755106:goto L755106;
case 0x755117:goto L755117;
case 0x755121:goto L755121;
default: throw Fault{Stop::unknown_pc,pc};
}
L755100:
// guest 0x755100
{
Step s(m,0x755100,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x755101
{
Step s(m,0x755101,5);
return s.call(0x755100,0x752ea0,0x755106);
}
L755106:
// guest 0x755106
{
Step s(m,0x755106,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x755108
{
Step s(m,0x755108,2);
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
// guest 0x75510a
{
Step s(m,0x75510a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L755124;
}
// guest 0x75510c
{
Step s(m,0x75510c,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x755110
{
Step s(m,0x755110,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x755112
{
Step s(m,0x755112,5);
return s.call(0x755100,0x7537f0,0x755117);
}
L755117:
// guest 0x755117
{
Step s(m,0x755117,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x755119
{
Step s(m,0x755119,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L755128;
}
// guest 0x75511b
{
Step s(m,0x75511b,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75511c
{
Step s(m,0x75511c,5);
return s.call(0x755100,0x7539d0,0x755121);
}
L755121:
// guest 0x755121
{
Step s(m,0x755121,3);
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
L755124:
// guest 0x755124
{
Step s(m,0x755124,2);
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
// guest 0x755126
{
Step s(m,0x755126,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x755127
{
Step s(m,0x755127,1);
return s.ret(0);
}
L755128:
// guest 0x755128
{
Step s(m,0x755128,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75512b
{
Step s(m,0x75512b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75512e
{
Step s(m,0x75512e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x755131
{
Step s(m,0x755131,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x755133
{
Step s(m,0x755133,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x755135
{
Step s(m,0x755135,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x755136
{
Step s(m,0x755136,1);
return s.ret(0);
}
}
Transfer fn_756230(Machine& m,u32 pc){
switch(pc){
case 0x756230:goto L756230;
case 0x756282:goto L756282;
case 0x7562a4:goto L7562a4;
case 0x7562b0:goto L7562b0;
case 0x7562d4:goto L7562d4;
case 0x7562ed:goto L7562ed;
default: throw Fault{Stop::unknown_pc,pc};
}
L756230:
// guest 0x756230
{
Step s(m,0x756230,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756236
{
Step s(m,0x756236,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x75623b
{
Step s(m,0x75623b,2);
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
// guest 0x75623d
{
Step s(m,0x75623d,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x756244
{
Step s(m,0x756244,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756245
{
Step s(m,0x756245,6);
s.put(24,4,s.load(0xa35940u,4));
s.retire();
}
// guest 0x75624b
{
Step s(m,0x75624b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75624d
{
Step s(m,0x75624d,3);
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
// guest 0x756250
{
Step s(m,0x756250,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7562c3;
}
L756252:
// guest 0x756252
{
Step s(m,0x756252,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x756258
{
Step s(m,0x756258,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x75625f
{
Step s(m,0x75625f,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x756264
{
Step s(m,0x756264,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756269
{
Step s(m,0x756269,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75626d
{
Step s(m,0x75626d,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x756271
{
Step s(m,0x756271,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756273
{
Step s(m,0x756273,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756274
{
Step s(m,0x756274,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x756279
{
Step s(m,0x756279,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75627d
{
Step s(m,0x75627d,5);
return s.call(0x756230,0x695020,0x756282);
}
L756282:
// guest 0x756282
{
Step s(m,0x756282,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x756284
{
Step s(m,0x756284,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x756288
{
Step s(m,0x756288,3);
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
// guest 0x75628b
{
Step s(m,0x75628b,2);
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
// guest 0x75628d
{
Step s(m,0x75628d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L756290:
// guest 0x756290
{
Step s(m,0x756290,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x756292
{
Step s(m,0x756292,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x756295
{
Step s(m,0x756295,3);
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
// guest 0x756298
{
Step s(m,0x756298,2);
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
// guest 0x75629a
{
Step s(m,0x75629a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756290;
}
// guest 0x75629c
{
Step s(m,0x75629c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75629e
{
Step s(m,0x75629e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75629f
{
Step s(m,0x75629f,5);
return s.call(0x756230,0x72e920,0x7562a4);
}
L7562a4:
// guest 0x7562a4
{
Step s(m,0x7562a4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7562a5
{
Step s(m,0x7562a5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7562a9
{
Step s(m,0x7562a9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7562aa
{
Step s(m,0x7562aa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7562ab
{
Step s(m,0x7562ab,5);
return s.call(0x756230,0x6e9fa0,0x7562b0);
}
L7562b0:
// guest 0x7562b0
{
Step s(m,0x7562b0,3);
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
// guest 0x7562b3
{
Step s(m,0x7562b3,3);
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
// guest 0x7562b6
{
Step s(m,0x7562b6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7562db;
}
// guest 0x7562b8
{
Step s(m,0x7562b8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7562bb
{
Step s(m,0x7562bb,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7562be
{
Step s(m,0x7562be,3);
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
// guest 0x7562c1
{
Step s(m,0x7562c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756252;
}
L7562c3:
// guest 0x7562c3
{
Step s(m,0x7562c3,2);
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
// guest 0x7562c5
{
Step s(m,0x7562c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7562c6
{
Step s(m,0x7562c6,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7562cd
{
Step s(m,0x7562cd,2);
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
// guest 0x7562cf
{
Step s(m,0x7562cf,5);
return s.call(0x756230,0x694b8e,0x7562d4);
}
L7562d4:
// guest 0x7562d4
{
Step s(m,0x7562d4,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7562da
{
Step s(m,0x7562da,1);
return s.ret(0);
}
L7562db:
// guest 0x7562db
{
Step s(m,0x7562db,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7562e2
{
Step s(m,0x7562e2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7562e3
{
Step s(m,0x7562e3,2);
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
// guest 0x7562e5
{
Step s(m,0x7562e5,3);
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
// guest 0x7562e8
{
Step s(m,0x7562e8,5);
return s.call(0x756230,0x694b8e,0x7562ed);
}
L7562ed:
// guest 0x7562ed
{
Step s(m,0x7562ed,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7562f3
{
Step s(m,0x7562f3,1);
return s.ret(0);
}
}
Transfer fn_756400(Machine& m,u32 pc){
switch(pc){
case 0x756400:goto L756400;
default: throw Fault{Stop::unknown_pc,pc};
}
L756400:
// guest 0x756400
{
Step s(m,0x756400,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756401
{
Step s(m,0x756401,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756402
{
Step s(m,0x756402,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756403
{
Step s(m,0x756403,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x756407
{
Step s(m,0x756407,2);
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
// guest 0x756409
{
Step s(m,0x756409,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75640a
{
Step s(m,0x75640a,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7564a9;
}
// guest 0x756410
{
Step s(m,0x756410,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x756414
{
Step s(m,0x756414,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x756418
{
Step s(m,0x756418,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x75641c
{
Step s(m,0x75641c,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L756420:
// guest 0x756420
{
Step s(m,0x756420,3);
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
// guest 0x756423
{
Step s(m,0x756423,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x756425
{
Step s(m,0x756425,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x756427
{
Step s(m,0x756427,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7564b0;
}
// guest 0x75642d
{
Step s(m,0x75642d,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x80u,8));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,8));
[[maybe_unused]] const Word t3=sub(t0,0x80u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x756430
{
Step s(m,0x756430,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756447;
}
// guest 0x756432
{
Step s(m,0x756432,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x756434
{
Step s(m,0x756434,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x756438
{
Step s(m,0x756438,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x75643b
{
Step s(m,0x75643b,3);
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
// guest 0x75643e
{
Step s(m,0x75643e,3);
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
// guest 0x756441
{
Step s(m,0x756441,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x756445
{
Step s(m,0x756445,2);
s.retire();
goto L75649b;
}
L756447:
// guest 0x756447
{
Step s(m,0x756447,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x75644a
{
Step s(m,0x75644a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7564b8;
}
// guest 0x75644c
{
Step s(m,0x75644c,3);
s.put(24,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x75644f
{
Step s(m,0x75644f,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756451
{
Step s(m,0x756451,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756453
{
Step s(m,0x756453,7);
[[maybe_unused]] const Word t0=add(0x8e81d0u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(12,4,t3);
s.retire();
}
// guest 0x75645a
{
Step s(m,0x75645a,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75645c
{
Step s(m,0x75645c,2);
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
// guest 0x75645e
{
Step s(m,0x75645e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7564c2;
}
// guest 0x756460
{
Step s(m,0x756460,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x756463
{
Step s(m,0x756463,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8e81d4u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x756469
{
Step s(m,0x756469,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(s.reg(4,1),t0,8));
s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75646b
{
Step s(m,0x75646b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7564c2;
}
// guest 0x75646d
{
Step s(m,0x75646d,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8e81d5u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(4,1),t2,8));
s.set_flag(516,((s.reg(4,1)^t2^(s.reg(4,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(4,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x756473
{
Step s(m,0x756473,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7564c2;
}
// guest 0x756475
{
Step s(m,0x756475,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x756478
{
Step s(m,0x756478,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x75647b
{
Step s(m,0x75647b,2);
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
// guest 0x75647d
{
Step s(m,0x75647d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75647f
{
Step s(m,0x75647f,4);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,2,t2);
s.retire();
}
// guest 0x756483
{
Step s(m,0x756483,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x756486
{
Step s(m,0x756486,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x756488
{
Step s(m,0x756488,5);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x75648d
{
Step s(m,0x75648d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7564c2;
}
// guest 0x75648f
{
Step s(m,0x75648f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x756492
{
Step s(m,0x756492,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1-0x2u))>>4)&1);
s.set_flag(523,sborrow(t1,0x2u,32));
[[maybe_unused]] const Word t4=sub(t1,0x2u,32);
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
// guest 0x756497
{
Step s(m,0x756497,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L75649b:
// guest 0x75649b
{
Step s(m,0x75649b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75649e
{
Step s(m,0x75649e,3);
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
// guest 0x7564a1
{
Step s(m,0x7564a1,2);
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
// guest 0x7564a3
{
Step s(m,0x7564a3,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L756420;
}
L7564a9:
// guest 0x7564a9
{
Step s(m,0x7564a9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7564aa
{
Step s(m,0x7564aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7564ab
{
Step s(m,0x7564ab,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7564ac
{
Step s(m,0x7564ac,2);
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
// guest 0x7564ae
{
Step s(m,0x7564ae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7564af
{
Step s(m,0x7564af,1);
return s.ret(0);
}
L7564b0:
// guest 0x7564b0
{
Step s(m,0x7564b0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7564b1
{
Step s(m,0x7564b1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7564b2
{
Step s(m,0x7564b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7564b3
{
Step s(m,0x7564b3,3);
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
// guest 0x7564b6
{
Step s(m,0x7564b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7564b7
{
Step s(m,0x7564b7,1);
return s.ret(0);
}
L7564b8:
// guest 0x7564b8
{
Step s(m,0x7564b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7564b9
{
Step s(m,0x7564b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7564ba
{
Step s(m,0x7564ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7564bb
{
Step s(m,0x7564bb,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x7564c0
{
Step s(m,0x7564c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7564c1
{
Step s(m,0x7564c1,1);
return s.ret(0);
}
L7564c2:
// guest 0x7564c2
{
Step s(m,0x7564c2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7564c3
{
Step s(m,0x7564c3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7564c4
{
Step s(m,0x7564c4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7564c5
{
Step s(m,0x7564c5,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x7564ca
{
Step s(m,0x7564ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7564cb
{
Step s(m,0x7564cb,1);
return s.ret(0);
}
}
Transfer fn_756620(Machine& m,u32 pc){
switch(pc){
case 0x756620:goto L756620;
default: throw Fault{Stop::unknown_pc,pc};
}
L756620:
// guest 0x756620
{
Step s(m,0x756620,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756621
{
Step s(m,0x756621,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756622
{
Step s(m,0x756622,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756623
{
Step s(m,0x756623,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x756627
{
Step s(m,0x756627,2);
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
// guest 0x756629
{
Step s(m,0x756629,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75662a
{
Step s(m,0x75662a,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75670b;
}
// guest 0x756630
{
Step s(m,0x756630,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x756634
{
Step s(m,0x756634,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x756638
{
Step s(m,0x756638,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x75663c
{
Step s(m,0x75663c,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L756640:
// guest 0x756640
{
Step s(m,0x756640,3);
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
// guest 0x756643
{
Step s(m,0x756643,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x756645
{
Step s(m,0x756645,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x756647
{
Step s(m,0x756647,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L756712;
}
// guest 0x75664d
{
Step s(m,0x75664d,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x80u,8));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,8));
[[maybe_unused]] const Word t3=sub(t0,0x80u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x756650
{
Step s(m,0x756650,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75666a;
}
// guest 0x756652
{
Step s(m,0x756652,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x756654
{
Step s(m,0x756654,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x756658
{
Step s(m,0x756658,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x75665b
{
Step s(m,0x75665b,3);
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
// guest 0x75665e
{
Step s(m,0x75665e,3);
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
// guest 0x756661
{
Step s(m,0x756661,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x756665
{
Step s(m,0x756665,5);
s.retire();
goto L7566fd;
}
L75666a:
// guest 0x75666a
{
Step s(m,0x75666a,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x75666d
{
Step s(m,0x75666d,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75671a;
}
// guest 0x756673
{
Step s(m,0x756673,3);
s.put(24,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x756676
{
Step s(m,0x756676,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756678
{
Step s(m,0x756678,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75667a
{
Step s(m,0x75667a,7);
[[maybe_unused]] const Word t0=add(0x8f3d98u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(12,4,t3);
s.retire();
}
// guest 0x756681
{
Step s(m,0x756681,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756683
{
Step s(m,0x756683,2);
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
// guest 0x756685
{
Step s(m,0x756685,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7566b6;
}
// guest 0x756687
{
Step s(m,0x756687,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x75668a
{
Step s(m,0x75668a,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8f3d9cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x756690
{
Step s(m,0x756690,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(s.reg(4,1),t0,8));
s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x756692
{
Step s(m,0x756692,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7566b6;
}
// guest 0x756694
{
Step s(m,0x756694,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8f3d9du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(4,1),t2,8));
s.set_flag(516,((s.reg(4,1)^t2^(s.reg(4,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(4,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x75669a
{
Step s(m,0x75669a,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7566b6;
}
// guest 0x75669c
{
Step s(m,0x75669c,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x75669f
{
Step s(m,0x75669f,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x7566a2
{
Step s(m,0x7566a2,2);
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
// guest 0x7566a4
{
Step s(m,0x7566a4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7566a6
{
Step s(m,0x7566a6,4);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,2,t2);
s.retire();
}
// guest 0x7566aa
{
Step s(m,0x7566aa,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x7566ad
{
Step s(m,0x7566ad,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7566af
{
Step s(m,0x7566af,5);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7566b4
{
Step s(m,0x7566b4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7566f1;
}
L7566b6:
// guest 0x7566b6
{
Step s(m,0x7566b6,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8e81d0u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7566bc
{
Step s(m,0x7566bc,2);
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
// guest 0x7566be
{
Step s(m,0x7566be,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756724;
}
// guest 0x7566c0
{
Step s(m,0x7566c0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7566c2
{
Step s(m,0x7566c2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x7566c5
{
Step s(m,0x7566c5,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8e81d4u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x7566cb
{
Step s(m,0x7566cb,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(s.reg(4,1),t0,8));
s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7566cd
{
Step s(m,0x7566cd,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L756724;
}
// guest 0x7566cf
{
Step s(m,0x7566cf,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8e81d5u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(4,1),t2,8));
s.set_flag(516,((s.reg(4,1)^t2^(s.reg(4,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(4,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7566d5
{
Step s(m,0x7566d5,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L756724;
}
// guest 0x7566d7
{
Step s(m,0x7566d7,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x7566da
{
Step s(m,0x7566da,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x7566dd
{
Step s(m,0x7566dd,2);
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
// guest 0x7566df
{
Step s(m,0x7566df,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7566e1
{
Step s(m,0x7566e1,4);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,2,t2);
s.retire();
}
// guest 0x7566e5
{
Step s(m,0x7566e5,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x7566e8
{
Step s(m,0x7566e8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7566ea
{
Step s(m,0x7566ea,5);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7566ef
{
Step s(m,0x7566ef,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756724;
}
L7566f1:
// guest 0x7566f1
{
Step s(m,0x7566f1,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7566f4
{
Step s(m,0x7566f4,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1-0x2u))>>4)&1);
s.set_flag(523,sborrow(t1,0x2u,32));
[[maybe_unused]] const Word t4=sub(t1,0x2u,32);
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
// guest 0x7566f9
{
Step s(m,0x7566f9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L7566fd:
// guest 0x7566fd
{
Step s(m,0x7566fd,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x756700
{
Step s(m,0x756700,3);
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
// guest 0x756703
{
Step s(m,0x756703,2);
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
// guest 0x756705
{
Step s(m,0x756705,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L756640;
}
L75670b:
// guest 0x75670b
{
Step s(m,0x75670b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75670c
{
Step s(m,0x75670c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75670d
{
Step s(m,0x75670d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75670e
{
Step s(m,0x75670e,2);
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
// guest 0x756710
{
Step s(m,0x756710,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756711
{
Step s(m,0x756711,1);
return s.ret(0);
}
L756712:
// guest 0x756712
{
Step s(m,0x756712,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756713
{
Step s(m,0x756713,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756714
{
Step s(m,0x756714,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756715
{
Step s(m,0x756715,3);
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
// guest 0x756718
{
Step s(m,0x756718,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756719
{
Step s(m,0x756719,1);
return s.ret(0);
}
L75671a:
// guest 0x75671a
{
Step s(m,0x75671a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75671b
{
Step s(m,0x75671b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75671c
{
Step s(m,0x75671c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75671d
{
Step s(m,0x75671d,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x756722
{
Step s(m,0x756722,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756723
{
Step s(m,0x756723,1);
return s.ret(0);
}
L756724:
// guest 0x756724
{
Step s(m,0x756724,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756725
{
Step s(m,0x756725,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756726
{
Step s(m,0x756726,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756727
{
Step s(m,0x756727,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x75672c
{
Step s(m,0x75672c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75672d
{
Step s(m,0x75672d,1);
return s.ret(0);
}
}
Transfer fn_7568a0(Machine& m,u32 pc){
switch(pc){
case 0x7568a0:goto L7568a0;
case 0x7568f2:goto L7568f2;
case 0x756914:goto L756914;
case 0x756920:goto L756920;
case 0x756944:goto L756944;
case 0x75695d:goto L75695d;
default: throw Fault{Stop::unknown_pc,pc};
}
L7568a0:
// guest 0x7568a0
{
Step s(m,0x7568a0,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7568a6
{
Step s(m,0x7568a6,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x7568ab
{
Step s(m,0x7568ab,2);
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
// guest 0x7568ad
{
Step s(m,0x7568ad,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7568b4
{
Step s(m,0x7568b4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7568b5
{
Step s(m,0x7568b5,6);
s.put(24,4,s.load(0xa35968u,4));
s.retire();
}
// guest 0x7568bb
{
Step s(m,0x7568bb,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7568bd
{
Step s(m,0x7568bd,3);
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
// guest 0x7568c0
{
Step s(m,0x7568c0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756933;
}
L7568c2:
// guest 0x7568c2
{
Step s(m,0x7568c2,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x7568c8
{
Step s(m,0x7568c8,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x7568cf
{
Step s(m,0x7568cf,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x7568d4
{
Step s(m,0x7568d4,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7568d9
{
Step s(m,0x7568d9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7568dd
{
Step s(m,0x7568dd,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7568e1
{
Step s(m,0x7568e1,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7568e3
{
Step s(m,0x7568e3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7568e4
{
Step s(m,0x7568e4,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x7568e9
{
Step s(m,0x7568e9,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7568ed
{
Step s(m,0x7568ed,5);
return s.call(0x7568a0,0x695020,0x7568f2);
}
L7568f2:
// guest 0x7568f2
{
Step s(m,0x7568f2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7568f4
{
Step s(m,0x7568f4,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7568f8
{
Step s(m,0x7568f8,3);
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
// guest 0x7568fb
{
Step s(m,0x7568fb,2);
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
// guest 0x7568fd
{
Step s(m,0x7568fd,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L756900:
// guest 0x756900
{
Step s(m,0x756900,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x756902
{
Step s(m,0x756902,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x756905
{
Step s(m,0x756905,3);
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
// guest 0x756908
{
Step s(m,0x756908,2);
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
// guest 0x75690a
{
Step s(m,0x75690a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756900;
}
// guest 0x75690c
{
Step s(m,0x75690c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75690e
{
Step s(m,0x75690e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75690f
{
Step s(m,0x75690f,5);
return s.call(0x7568a0,0x72e920,0x756914);
}
L756914:
// guest 0x756914
{
Step s(m,0x756914,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756915
{
Step s(m,0x756915,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x756919
{
Step s(m,0x756919,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75691a
{
Step s(m,0x75691a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75691b
{
Step s(m,0x75691b,5);
return s.call(0x7568a0,0x6e9fa0,0x756920);
}
L756920:
// guest 0x756920
{
Step s(m,0x756920,3);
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
// guest 0x756923
{
Step s(m,0x756923,3);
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
// guest 0x756926
{
Step s(m,0x756926,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75694b;
}
// guest 0x756928
{
Step s(m,0x756928,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75692b
{
Step s(m,0x75692b,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75692e
{
Step s(m,0x75692e,3);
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
// guest 0x756931
{
Step s(m,0x756931,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7568c2;
}
L756933:
// guest 0x756933
{
Step s(m,0x756933,2);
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
// guest 0x756935
{
Step s(m,0x756935,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756936
{
Step s(m,0x756936,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75693d
{
Step s(m,0x75693d,2);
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
// guest 0x75693f
{
Step s(m,0x75693f,5);
return s.call(0x7568a0,0x694b8e,0x756944);
}
L756944:
// guest 0x756944
{
Step s(m,0x756944,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75694a
{
Step s(m,0x75694a,1);
return s.ret(0);
}
L75694b:
// guest 0x75694b
{
Step s(m,0x75694b,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x756952
{
Step s(m,0x756952,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756953
{
Step s(m,0x756953,2);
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
// guest 0x756955
{
Step s(m,0x756955,3);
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
// guest 0x756958
{
Step s(m,0x756958,5);
return s.call(0x7568a0,0x694b8e,0x75695d);
}
L75695d:
// guest 0x75695d
{
Step s(m,0x75695d,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756963
{
Step s(m,0x756963,1);
return s.ret(0);
}
}
Transfer fn_756c70(Machine& m,u32 pc){
switch(pc){
case 0x756c70:goto L756c70;
default: throw Fault{Stop::unknown_pc,pc};
}
L756c70:
// guest 0x756c70
{
Step s(m,0x756c70,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756c71
{
Step s(m,0x756c71,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x756c75
{
Step s(m,0x756c75,2);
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
// guest 0x756c77
{
Step s(m,0x756c77,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756c78
{
Step s(m,0x756c78,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756c79
{
Step s(m,0x756c79,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756c7a
{
Step s(m,0x756c7a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x756c7b
{
Step s(m,0x756c7b,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L756d82;
}
// guest 0x756c81
{
Step s(m,0x756c81,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x756c85
{
Step s(m,0x756c85,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x756c89
{
Step s(m,0x756c89,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L756c90:
// guest 0x756c90
{
Step s(m,0x756c90,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x756c92
{
Step s(m,0x756c92,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x756c94
{
Step s(m,0x756c94,5);
s.put(12,4,0x1u);
s.retire();
}
// guest 0x756c99
{
Step s(m,0x756c99,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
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
// guest 0x756c9d
{
Step s(m,0x756c9d,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L756d8a;
}
// guest 0x756ca3
{
Step s(m,0x756ca3,2);
s.set_flag(512,less(s.reg(0,1),0x80u,8));
s.set_flag(516,((s.reg(0,1)^0x80u^(s.reg(0,1)-0x80u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x80u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x80u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756ca5
{
Step s(m,0x756ca5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756cc0;
}
// guest 0x756ca7
{
Step s(m,0x756ca7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x756ca9
{
Step s(m,0x756ca9,4);
s.put(0,2,zext(s.reg(0,1),8,16));
s.retire();
}
// guest 0x756cad
{
Step s(m,0x756cad,3);
[[maybe_unused]] const Word t0=s.reg(0,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x756cb0
{
Step s(m,0x756cb0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,s.reg(12,4),32));
s.set_flag(516,((t0^s.reg(12,4)^(t0+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(12,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(12,4),32);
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
// guest 0x756cb2
{
Step s(m,0x756cb2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x756cb5
{
Step s(m,0x756cb5,2);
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
// guest 0x756cb7
{
Step s(m,0x756cb7,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
// guest 0x756cbb
{
Step s(m,0x756cbb,5);
s.retire();
goto L756d76;
}
L756cc0:
// guest 0x756cc0
{
Step s(m,0x756cc0,3);
[[maybe_unused]] const Word t0=s.reg(8,4);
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
// guest 0x756cc3
{
Step s(m,0x756cc3,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L756d93;
}
// guest 0x756cc9
{
Step s(m,0x756cc9,3);
s.put(20,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x756ccc
{
Step s(m,0x756ccc,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x756cce
{
Step s(m,0x756cce,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),0x80u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x756cd3
{
Step s(m,0x756cd3,2);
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
// guest 0x756cd5
{
Step s(m,0x756cd5,2);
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
// guest 0x756cd7
{
Step s(m,0x756cd7,7);
[[maybe_unused]] const Word t0=add(0x8f93a8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(8,4,t3);
s.retire();
}
// guest 0x756cde
{
Step s(m,0x756cde,2);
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
// guest 0x756ce0
{
Step s(m,0x756ce0,2);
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
// guest 0x756ce2
{
Step s(m,0x756ce2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x756ce6
{
Step s(m,0x756ce6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756d26;
}
// guest 0x756ce8
{
Step s(m,0x756ce8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x756ceb
{
Step s(m,0x756ceb,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8f93acu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x756cf1
{
Step s(m,0x756cf1,2);
s.put(4,1,s.reg(8,1));
s.retire();
}
// guest 0x756cf3
{
Step s(m,0x756cf3,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,1,bit_xor(s.reg(4,1),0x80u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x756cf6
{
Step s(m,0x756cf6,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(4,1),t0,8));
s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x756cf8
{
Step s(m,0x756cf8,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L756d26;
}
// guest 0x756cfa
{
Step s(m,0x756cfa,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8f93adu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(4,1),t2,8));
s.set_flag(516,((s.reg(4,1)^t2^(s.reg(4,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(4,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x756d00
{
Step s(m,0x756d00,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L756d26;
}
// guest 0x756d02
{
Step s(m,0x756d02,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x756d04
{
Step s(m,0x756d04,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x756d07
{
Step s(m,0x756d07,3);
s.put(0,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x756d0a
{
Step s(m,0x756d0a,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),0x80u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x756d10
{
Step s(m,0x756d10,2);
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
// guest 0x756d12
{
Step s(m,0x756d12,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x756d16
{
Step s(m,0x756d16,4);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(8,2,t2);
s.retire();
}
// guest 0x756d1a
{
Step s(m,0x756d1a,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x756d1d
{
Step s(m,0x756d1d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x756d1f
{
Step s(m,0x756d1f,5);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x756d24
{
Step s(m,0x756d24,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L756d64;
}
L756d26:
// guest 0x756d26
{
Step s(m,0x756d26,7);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x8fe710u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(8,4,t2);
s.retire();
}
// guest 0x756d2d
{
Step s(m,0x756d2d,2);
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
// guest 0x756d2f
{
Step s(m,0x756d2f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756d9e;
}
// guest 0x756d31
{
Step s(m,0x756d31,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x756d33
{
Step s(m,0x756d33,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x756d36
{
Step s(m,0x756d36,7);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x8fe714u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(4,1,t2);
s.retire();
}
// guest 0x756d3d
{
Step s(m,0x756d3d,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(0,1),t0,8));
s.set_flag(516,((s.reg(0,1)^t0^(s.reg(0,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(0,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x756d3f
{
Step s(m,0x756d3f,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L756d9e;
}
// guest 0x756d41
{
Step s(m,0x756d41,7);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x8fe715u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(0,1),t3,8));
s.set_flag(516,((s.reg(0,1)^t3^(s.reg(0,1)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t3,8));
[[maybe_unused]] const Word t6=sub(s.reg(0,1),t3,8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x756d48
{
Step s(m,0x756d48,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L756d9e;
}
// guest 0x756d4a
{
Step s(m,0x756d4a,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x756d4d
{
Step s(m,0x756d4d,3);
s.put(0,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x756d50
{
Step s(m,0x756d50,2);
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
// guest 0x756d52
{
Step s(m,0x756d52,4);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(8,2,t2);
s.retire();
}
// guest 0x756d56
{
Step s(m,0x756d56,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x756d58
{
Step s(m,0x756d58,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x756d5b
{
Step s(m,0x756d5b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x756d5d
{
Step s(m,0x756d5d,5);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x756d62
{
Step s(m,0x756d62,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L756d9e;
}
L756d64:
// guest 0x756d64
{
Step s(m,0x756d64,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x756d67
{
Step s(m,0x756d67,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x756d6b
{
Step s(m,0x756d6b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x756d6e
{
Step s(m,0x756d6e,3);
s.set_flag(512,less(s.reg(8,4),0x2u,32));
s.set_flag(516,((s.reg(8,4)^0x2u^(s.reg(8,4)-0x2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x2u,32));
s.put(8,4,sub(s.reg(8,4),0x2u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x756d71
{
Step s(m,0x756d71,5);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1-0x1u))>>4)&1);
s.set_flag(523,sborrow(t1,0x1u,32));
[[maybe_unused]] const Word t4=sub(t1,0x1u,32);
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
L756d76:
// guest 0x756d76
{
Step s(m,0x756d76,2);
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
// guest 0x756d78
{
Step s(m,0x756d78,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x756d7c
{
Step s(m,0x756d7c,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L756c90;
}
L756d82:
// guest 0x756d82
{
Step s(m,0x756d82,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756d83
{
Step s(m,0x756d83,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756d84
{
Step s(m,0x756d84,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756d85
{
Step s(m,0x756d85,2);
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
// guest 0x756d87
{
Step s(m,0x756d87,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756d88
{
Step s(m,0x756d88,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x756d89
{
Step s(m,0x756d89,1);
return s.ret(0);
}
L756d8a:
// guest 0x756d8a
{
Step s(m,0x756d8a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756d8b
{
Step s(m,0x756d8b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756d8c
{
Step s(m,0x756d8c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756d8d
{
Step s(m,0x756d8d,3);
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
// guest 0x756d90
{
Step s(m,0x756d90,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756d91
{
Step s(m,0x756d91,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x756d92
{
Step s(m,0x756d92,1);
return s.ret(0);
}
L756d93:
// guest 0x756d93
{
Step s(m,0x756d93,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756d94
{
Step s(m,0x756d94,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756d95
{
Step s(m,0x756d95,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756d96
{
Step s(m,0x756d96,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x756d9b
{
Step s(m,0x756d9b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756d9c
{
Step s(m,0x756d9c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x756d9d
{
Step s(m,0x756d9d,1);
return s.ret(0);
}
L756d9e:
// guest 0x756d9e
{
Step s(m,0x756d9e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x756d9f
{
Step s(m,0x756d9f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x756da0
{
Step s(m,0x756da0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x756da1
{
Step s(m,0x756da1,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x756da6
{
Step s(m,0x756da6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x756da7
{
Step s(m,0x756da7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x756da8
{
Step s(m,0x756da8,1);
return s.ret(0);
}
}
Transfer fn_757350(Machine& m,u32 pc){
switch(pc){
case 0x757350:goto L757350;
case 0x7573a2:goto L7573a2;
case 0x7573c4:goto L7573c4;
case 0x7573d0:goto L7573d0;
case 0x7573f4:goto L7573f4;
case 0x75740d:goto L75740d;
default: throw Fault{Stop::unknown_pc,pc};
}
L757350:
// guest 0x757350
{
Step s(m,0x757350,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757356
{
Step s(m,0x757356,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x75735b
{
Step s(m,0x75735b,2);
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
// guest 0x75735d
{
Step s(m,0x75735d,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x757364
{
Step s(m,0x757364,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757365
{
Step s(m,0x757365,6);
s.put(24,4,s.load(0xa35990u,4));
s.retire();
}
// guest 0x75736b
{
Step s(m,0x75736b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75736d
{
Step s(m,0x75736d,3);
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
// guest 0x757370
{
Step s(m,0x757370,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7573e3;
}
L757372:
// guest 0x757372
{
Step s(m,0x757372,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x757378
{
Step s(m,0x757378,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x75737f
{
Step s(m,0x75737f,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x757384
{
Step s(m,0x757384,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757389
{
Step s(m,0x757389,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75738d
{
Step s(m,0x75738d,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x757391
{
Step s(m,0x757391,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757393
{
Step s(m,0x757393,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757394
{
Step s(m,0x757394,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x757399
{
Step s(m,0x757399,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75739d
{
Step s(m,0x75739d,5);
return s.call(0x757350,0x695020,0x7573a2);
}
L7573a2:
// guest 0x7573a2
{
Step s(m,0x7573a2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7573a4
{
Step s(m,0x7573a4,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7573a8
{
Step s(m,0x7573a8,3);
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
// guest 0x7573ab
{
Step s(m,0x7573ab,2);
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
// guest 0x7573ad
{
Step s(m,0x7573ad,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L7573b0:
// guest 0x7573b0
{
Step s(m,0x7573b0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7573b2
{
Step s(m,0x7573b2,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x7573b5
{
Step s(m,0x7573b5,3);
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
// guest 0x7573b8
{
Step s(m,0x7573b8,2);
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
// guest 0x7573ba
{
Step s(m,0x7573ba,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7573b0;
}
// guest 0x7573bc
{
Step s(m,0x7573bc,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7573be
{
Step s(m,0x7573be,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7573bf
{
Step s(m,0x7573bf,5);
return s.call(0x757350,0x72e920,0x7573c4);
}
L7573c4:
// guest 0x7573c4
{
Step s(m,0x7573c4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7573c5
{
Step s(m,0x7573c5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7573c9
{
Step s(m,0x7573c9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7573ca
{
Step s(m,0x7573ca,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7573cb
{
Step s(m,0x7573cb,5);
return s.call(0x757350,0x6e9fa0,0x7573d0);
}
L7573d0:
// guest 0x7573d0
{
Step s(m,0x7573d0,3);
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
// guest 0x7573d3
{
Step s(m,0x7573d3,3);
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
// guest 0x7573d6
{
Step s(m,0x7573d6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7573fb;
}
// guest 0x7573d8
{
Step s(m,0x7573d8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7573db
{
Step s(m,0x7573db,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7573de
{
Step s(m,0x7573de,3);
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
// guest 0x7573e1
{
Step s(m,0x7573e1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757372;
}
L7573e3:
// guest 0x7573e3
{
Step s(m,0x7573e3,2);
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
// guest 0x7573e5
{
Step s(m,0x7573e5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7573e6
{
Step s(m,0x7573e6,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7573ed
{
Step s(m,0x7573ed,2);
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
// guest 0x7573ef
{
Step s(m,0x7573ef,5);
return s.call(0x757350,0x694b8e,0x7573f4);
}
L7573f4:
// guest 0x7573f4
{
Step s(m,0x7573f4,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7573fa
{
Step s(m,0x7573fa,1);
return s.ret(0);
}
L7573fb:
// guest 0x7573fb
{
Step s(m,0x7573fb,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x757402
{
Step s(m,0x757402,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x757403
{
Step s(m,0x757403,2);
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
// guest 0x757405
{
Step s(m,0x757405,3);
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
// guest 0x757408
{
Step s(m,0x757408,5);
return s.call(0x757350,0x694b8e,0x75740d);
}
L75740d:
// guest 0x75740d
{
Step s(m,0x75740d,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757413
{
Step s(m,0x757413,1);
return s.ret(0);
}
}
Transfer fn_7576a0(Machine& m,u32 pc){
switch(pc){
case 0x7576a0:goto L7576a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7576a0:
// guest 0x7576a0
{
Step s(m,0x7576a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7576a1
{
Step s(m,0x7576a1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7576a2
{
Step s(m,0x7576a2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7576a3
{
Step s(m,0x7576a3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7576a4
{
Step s(m,0x7576a4,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7576a8
{
Step s(m,0x7576a8,2);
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
// guest 0x7576aa
{
Step s(m,0x7576aa,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7578b3;
}
// guest 0x7576b0
{
Step s(m,0x7576b0,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7576b4
{
Step s(m,0x7576b4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7576b8
{
Step s(m,0x7576b8,2);
s.retire();
goto L7576c0;
}
L7576c0:
// guest 0x7576c0
{
Step s(m,0x7576c0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7576c3
{
Step s(m,0x7576c3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7576c5
{
Step s(m,0x7576c5,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x7576ca
{
Step s(m,0x7576ca,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x7576ce
{
Step s(m,0x7576ce,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7578ba;
}
// guest 0x7576d4
{
Step s(m,0x7576d4,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x80u,8));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,8));
[[maybe_unused]] const Word t3=sub(t0,0x80u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7576d7
{
Step s(m,0x7576d7,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7576f3;
}
// guest 0x7576d9
{
Step s(m,0x7576d9,4);
s.put(0,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x7576dd
{
Step s(m,0x7576dd,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7576df
{
Step s(m,0x7576df,3);
[[maybe_unused]] const Word t0=s.reg(0,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x7576e2
{
Step s(m,0x7576e2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x7576e5
{
Step s(m,0x7576e5,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7576e8
{
Step s(m,0x7576e8,2);
s.set_flag(512,less(s.reg(28,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(8,4)^(s.reg(28,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(8,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7576ea
{
Step s(m,0x7576ea,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x7576ee
{
Step s(m,0x7576ee,5);
s.retire();
goto L7578a7;
}
L7576f3:
// guest 0x7576f3
{
Step s(m,0x7576f3,2);
s.put(12,1,s.reg(4,1));
s.retire();
}
// guest 0x7576f5
{
Step s(m,0x7576f5,3);
s.set_flag(512,carry(s.reg(12,1),0x60u,8));
s.set_flag(516,((s.reg(12,1)^0x60u^(s.reg(12,1)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,1),0x60u,8));
s.put(12,1,add(s.reg(12,1),0x60u,8));
s.set_flag(519,sless(s.reg(12,1),0x0u,8));
s.set_flag(518,equal(s.reg(12,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7576f8
{
Step s(m,0x7576f8,3);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(t0,0x3fu,8));
s.set_flag(516,((t0^0x3fu^(t0-0x3fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x3fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7576fb
{
Step s(m,0x7576fb,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757737;
}
// guest 0x7576fd
{
Step s(m,0x7576fd,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0xa0u,8));
s.set_flag(516,((t0^0xa0u^(t0-0xa0u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa0u,8));
[[maybe_unused]] const Word t3=sub(t0,0xa0u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757700
{
Step s(m,0x757700,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x757702
{
Step s(m,0x757702,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75771a;
}
// guest 0x757704
{
Step s(m,0x757704,5);
[[maybe_unused]] const Word t0=0xf8f0u;
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x757709
{
Step s(m,0x757709,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x75770c
{
Step s(m,0x75770c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75770f
{
Step s(m,0x75770f,2);
s.set_flag(512,less(s.reg(28,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(8,4)^(s.reg(28,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(8,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757711
{
Step s(m,0x757711,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x757715
{
Step s(m,0x757715,5);
s.retire();
goto L7578a7;
}
L75771a:
// guest 0x75771a
{
Step s(m,0x75771a,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x75771e
{
Step s(m,0x75771e,5);
s.set_flag(512,less(s.reg(4,2),0x140u,16));
s.set_flag(516,((s.reg(4,2)^0x140u^(s.reg(4,2)-0x140u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),0x140u,16));
s.put(4,2,sub(s.reg(4,2),0x140u,16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757723
{
Step s(m,0x757723,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x757726
{
Step s(m,0x757726,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x757729
{
Step s(m,0x757729,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75772c
{
Step s(m,0x75772c,2);
s.set_flag(512,less(s.reg(28,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(8,4)^(s.reg(28,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(8,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75772e
{
Step s(m,0x75772e,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x757732
{
Step s(m,0x757732,5);
s.retire();
goto L7578a7;
}
L757737:
// guest 0x757737
{
Step s(m,0x757737,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0xfdu,8));
s.set_flag(516,((t0^0xfdu^(t0-0xfdu))>>4)&1);
s.set_flag(523,sborrow(t0,0xfdu,8));
[[maybe_unused]] const Word t3=sub(t0,0xfdu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75773a
{
Step s(m,0x75773a,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L75775b;
}
// guest 0x75773c
{
Step s(m,0x75773c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75773e
{
Step s(m,0x75773e,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x757742
{
Step s(m,0x757742,5);
s.set_flag(512,less(s.reg(4,2),0x80cu,16));
s.set_flag(516,((s.reg(4,2)^0x80cu^(s.reg(4,2)-0x80cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),0x80cu,16));
s.put(4,2,sub(s.reg(4,2),0x80cu,16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757747
{
Step s(m,0x757747,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x75774a
{
Step s(m,0x75774a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x75774d
{
Step s(m,0x75774d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757750
{
Step s(m,0x757750,2);
s.set_flag(512,less(s.reg(28,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(8,4)^(s.reg(28,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(8,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757752
{
Step s(m,0x757752,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x757756
{
Step s(m,0x757756,5);
s.retire();
goto L7578a7;
}
L75775b:
// guest 0x75775b
{
Step s(m,0x75775b,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x75775e
{
Step s(m,0x75775e,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7578c2;
}
// guest 0x757764
{
Step s(m,0x757764,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x757767
{
Step s(m,0x757767,3);
s.put(8,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x75776a
{
Step s(m,0x75776a,7);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x922f70u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(28,4,t2);
s.retire();
}
// guest 0x757771
{
Step s(m,0x757771,2);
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
// guest 0x757773
{
Step s(m,0x757773,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7577ab;
}
// guest 0x757775
{
Step s(m,0x757775,7);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x922f74u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x75777c
{
Step s(m,0x75777c,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(0,1),t0,8));
s.set_flag(516,((s.reg(0,1)^t0^(s.reg(0,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(0,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75777e
{
Step s(m,0x75777e,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7577ab;
}
// guest 0x757780
{
Step s(m,0x757780,7);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x922f75u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(0,1),t3,8));
s.set_flag(516,((s.reg(0,1)^t3^(s.reg(0,1)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t3,8));
[[maybe_unused]] const Word t6=sub(s.reg(0,1),t3,8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x757787
{
Step s(m,0x757787,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7577ab;
}
// guest 0x757789
{
Step s(m,0x757789,3);
s.put(12,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x75778c
{
Step s(m,0x75778c,3);
s.put(20,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x75778f
{
Step s(m,0x75778f,2);
s.set_flag(512,less(s.reg(20,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(12,4)^(s.reg(20,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(12,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757791
{
Step s(m,0x757791,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(28,2,t2);
s.retire();
}
// guest 0x757795
{
Step s(m,0x757795,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x757797
{
Step s(m,0x757797,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x75779b
{
Step s(m,0x75779b,3);
[[maybe_unused]] const Word t0=s.reg(28,2);
s.store(s.reg(12,4),2,t0);
s.retire();
}
// guest 0x75779e
{
Step s(m,0x75779e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x7577a0
{
Step s(m,0x7577a0,5);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7577a5
{
Step s(m,0x7577a5,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757894;
}
L7577ab:
// guest 0x7577ab
{
Step s(m,0x7577ab,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x81u,8));
s.set_flag(516,((t0^0x81u^(t0-0x81u))>>4)&1);
s.set_flag(523,sborrow(t0,0x81u,8));
[[maybe_unused]] const Word t3=sub(t0,0x81u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7577ae
{
Step s(m,0x7577ae,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7577b5;
}
// guest 0x7577b0
{
Step s(m,0x7577b0,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x9fu,8));
s.set_flag(516,((t0^0x9fu^(t0-0x9fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x9fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x9fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7577b3
{
Step s(m,0x7577b3,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7577c3;
}
L7577b5:
// guest 0x7577b5
{
Step s(m,0x7577b5,2);
s.put(12,1,s.reg(4,1));
s.retire();
}
// guest 0x7577b7
{
Step s(m,0x7577b7,3);
s.set_flag(512,carry(s.reg(12,1),0x20u,8));
s.set_flag(516,((s.reg(12,1)^0x20u^(s.reg(12,1)+0x20u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,1),0x20u,8));
s.put(12,1,add(s.reg(12,1),0x20u,8));
s.set_flag(519,sless(s.reg(12,1),0x0u,8));
s.set_flag(518,equal(s.reg(12,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577ba
{
Step s(m,0x7577ba,3);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(t0,0xau,8));
s.set_flag(516,((t0^0xau^(t0-0xau))>>4)&1);
s.set_flag(523,sborrow(t0,0xau,8));
[[maybe_unused]] const Word t3=sub(t0,0xau,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7577bd
{
Step s(m,0x7577bd,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75784e;
}
L7577c3:
// guest 0x7577c3
{
Step s(m,0x7577c3,2);
s.set_flag(512,less(s.reg(0,1),0x40u,8));
s.set_flag(516,((s.reg(0,1)^0x40u^(s.reg(0,1)-0x40u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x40u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x40u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577c5
{
Step s(m,0x7577c5,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x7577c7
{
Step s(m,0x7577c7,2);
s.set_flag(512,less(s.reg(0,1),0x7eu,8));
s.set_flag(516,((s.reg(0,1)^0x7eu^(s.reg(0,1)-0x7eu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x7eu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x7eu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577c9
{
Step s(m,0x7577c9,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7577cf;
}
// guest 0x7577cb
{
Step s(m,0x7577cb,2);
s.set_flag(512,less(s.reg(0,1),0x80u,8));
s.set_flag(516,((s.reg(0,1)^0x80u^(s.reg(0,1)-0x80u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x80u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x80u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577cd
{
Step s(m,0x7577cd,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757844;
}
L7577cf:
// guest 0x7577cf
{
Step s(m,0x7577cf,2);
s.set_flag(512,less(s.reg(0,1),0xfcu,8));
s.set_flag(516,((s.reg(0,1)^0xfcu^(s.reg(0,1)-0xfcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xfcu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xfcu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577d1
{
Step s(m,0x7577d1,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x7577d3
{
Step s(m,0x7577d3,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0xe0u,8));
s.set_flag(516,((t0^0xe0u^(t0-0xe0u))>>4)&1);
s.set_flag(523,sborrow(t0,0xe0u,8));
[[maybe_unused]] const Word t3=sub(t0,0xe0u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7577d6
{
Step s(m,0x7577d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7577dd;
}
// guest 0x7577d8
{
Step s(m,0x7577d8,3);
s.set_flag(512,carry(s.reg(8,1),0x7fu,8));
s.set_flag(516,((s.reg(8,1)^0x7fu^(s.reg(8,1)+0x7fu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x7fu,8));
s.put(8,1,add(s.reg(8,1),0x7fu,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577db
{
Step s(m,0x7577db,2);
s.retire();
goto L7577e0;
}
L7577dd:
// guest 0x7577dd
{
Step s(m,0x7577dd,3);
s.set_flag(512,carry(s.reg(8,1),0x3fu,8));
s.set_flag(516,((s.reg(8,1)^0x3fu^(s.reg(8,1)+0x3fu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x3fu,8));
s.put(8,1,add(s.reg(8,1),0x3fu,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7577e0:
// guest 0x7577e0
{
Step s(m,0x7577e0,2);
s.set_flag(512,less(s.reg(0,1),0x80u,8));
s.set_flag(516,((s.reg(0,1)^0x80u^(s.reg(0,1)-0x80u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x80u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x80u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577e2
{
Step s(m,0x7577e2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7577e8;
}
// guest 0x7577e4
{
Step s(m,0x7577e4,2);
s.set_flag(512,carry(s.reg(0,1),0xc0u,8));
s.set_flag(516,((s.reg(0,1)^0xc0u^(s.reg(0,1)+0xc0u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,1),0xc0u,8));
s.put(0,1,add(s.reg(0,1),0xc0u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577e6
{
Step s(m,0x7577e6,2);
s.retire();
goto L7577ea;
}
L7577e8:
// guest 0x7577e8
{
Step s(m,0x7577e8,2);
s.set_flag(512,carry(s.reg(0,1),0xbfu,8));
s.set_flag(516,((s.reg(0,1)^0xbfu^(s.reg(0,1)+0xbfu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,1),0xbfu,8));
s.put(0,1,add(s.reg(0,1),0xbfu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7577ea:
// guest 0x7577ea
{
Step s(m,0x7577ea,2);
s.set_flag(512,less(s.reg(0,1),0x5eu,8));
s.set_flag(516,((s.reg(0,1)^0x5eu^(s.reg(0,1)-0x5eu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x5eu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x5eu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577ec
{
Step s(m,0x7577ec,3);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
s.put(4,1,t0);
s.retire();
}
// guest 0x7577ef
{
Step s(m,0x7577ef,2);
s.set_flag(512,carry(s.reg(8,1),s.reg(8,1),8));
s.set_flag(516,((s.reg(8,1)^s.reg(8,1)^(s.reg(8,1)+s.reg(8,1)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),s.reg(8,1),8));
s.put(8,1,add(s.reg(8,1),s.reg(8,1),8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577f1
{
Step s(m,0x7577f1,2);
s.set_flag(512,carry(s.reg(4,1),s.reg(8,1),8));
s.set_flag(516,((s.reg(4,1)^s.reg(8,1)^(s.reg(4,1)+s.reg(8,1)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,1),s.reg(8,1),8));
s.put(4,1,add(s.reg(4,1),s.reg(8,1),8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577f3
{
Step s(m,0x7577f3,3);
s.set_flag(512,carry(s.reg(4,1),0x21u,8));
s.set_flag(516,((s.reg(4,1)^0x21u^(s.reg(4,1)+0x21u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,1),0x21u,8));
s.put(4,1,add(s.reg(4,1),0x21u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577f6
{
Step s(m,0x7577f6,2);
s.set_flag(512,less(s.reg(0,1),0x5eu,8));
s.set_flag(516,((s.reg(0,1)^0x5eu^(s.reg(0,1)-0x5eu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x5eu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x5eu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7577f8
{
Step s(m,0x7577f8,3);
s.put(0,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x7577fb
{
Step s(m,0x7577fb,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757800;
}
// guest 0x7577fd
{
Step s(m,0x7577fd,3);
s.set_flag(512,less(s.reg(0,4),0x5eu,32));
s.set_flag(516,((s.reg(0,4)^0x5eu^(s.reg(0,4)-0x5eu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x5eu,32));
s.put(0,4,sub(s.reg(0,4),0x5eu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L757800:
// guest 0x757800
{
Step s(m,0x757800,2);
s.set_flag(512,carry(s.reg(0,1),0x21u,8));
s.set_flag(516,((s.reg(0,1)^0x21u^(s.reg(0,1)+0x21u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,1),0x21u,8));
s.put(0,1,add(s.reg(0,1),0x21u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757802
{
Step s(m,0x757802,2);
s.put(8,1,s.reg(0,1));
s.retire();
}
// guest 0x757804
{
Step s(m,0x757804,3);
s.put(0,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757807
{
Step s(m,0x757807,2);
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
// guest 0x757809
{
Step s(m,0x757809,2);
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
// guest 0x75780b
{
Step s(m,0x75780b,7);
[[maybe_unused]] const Word t0=add(0x913390u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(28,4,t3);
s.retire();
}
// guest 0x757812
{
Step s(m,0x757812,2);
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
// guest 0x757814
{
Step s(m,0x757814,2);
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
// guest 0x757816
{
Step s(m,0x757816,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x757818
{
Step s(m,0x757818,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x913394u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x75781e
{
Step s(m,0x75781e,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757820
{
Step s(m,0x757820,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x757822
{
Step s(m,0x757822,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x913395u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757828
{
Step s(m,0x757828,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x75782a
{
Step s(m,0x75782a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75782c
{
Step s(m,0x75782c,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x75782f
{
Step s(m,0x75782f,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x757832
{
Step s(m,0x757832,2);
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
// guest 0x757834
{
Step s(m,0x757834,4);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,2,t2);
s.retire();
}
// guest 0x757838
{
Step s(m,0x757838,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x75783b
{
Step s(m,0x75783b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75783d
{
Step s(m,0x75783d,5);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x757842
{
Step s(m,0x757842,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757894;
}
L757844:
// guest 0x757844
{
Step s(m,0x757844,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x757845
{
Step s(m,0x757845,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x757846
{
Step s(m,0x757846,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x757847
{
Step s(m,0x757847,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x75784c
{
Step s(m,0x75784c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75784d
{
Step s(m,0x75784d,1);
return s.ret(0);
}
L75784e:
// guest 0x75784e
{
Step s(m,0x75784e,2);
s.put(8,1,s.reg(4,1));
s.retire();
}
// guest 0x757850
{
Step s(m,0x757850,3);
s.set_flag(512,carry(s.reg(8,1),0x10u,8));
s.set_flag(516,((s.reg(8,1)^0x10u^(s.reg(8,1)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x10u,8));
s.put(8,1,add(s.reg(8,1),0x10u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757853
{
Step s(m,0x757853,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x9u,8));
s.set_flag(516,((t0^0x9u^(t0-0x9u))>>4)&1);
s.set_flag(523,sborrow(t0,0x9u,8));
[[maybe_unused]] const Word t3=sub(t0,0x9u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757856
{
Step s(m,0x757856,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757844;
}
// guest 0x757858
{
Step s(m,0x757858,2);
s.set_flag(512,less(s.reg(0,1),0x40u,8));
s.set_flag(516,((s.reg(0,1)^0x40u^(s.reg(0,1)-0x40u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x40u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x40u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75785a
{
Step s(m,0x75785a,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757860;
}
// guest 0x75785c
{
Step s(m,0x75785c,2);
s.set_flag(512,less(s.reg(0,1),0x7eu,8));
s.set_flag(516,((s.reg(0,1)^0x7eu^(s.reg(0,1)-0x7eu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x7eu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x7eu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75785e
{
Step s(m,0x75785e,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75786a;
}
L757860:
// guest 0x757860
{
Step s(m,0x757860,2);
s.put(8,1,s.reg(0,1));
s.retire();
}
// guest 0x757862
{
Step s(m,0x757862,3);
s.set_flag(512,carry(s.reg(8,1),0x80u,8));
s.set_flag(516,((s.reg(8,1)^0x80u^(s.reg(8,1)+0x80u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x80u,8));
s.put(8,1,add(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757865
{
Step s(m,0x757865,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7cu,8));
s.set_flag(516,((t0^0x7cu^(t0-0x7cu))>>4)&1);
s.set_flag(523,sborrow(t0,0x7cu,8));
[[maybe_unused]] const Word t3=sub(t0,0x7cu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757868
{
Step s(m,0x757868,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757844;
}
L75786a:
// guest 0x75786a
{
Step s(m,0x75786a,2);
s.set_flag(512,less(s.reg(0,1),0x80u,8));
s.set_flag(516,((s.reg(0,1)^0x80u^(s.reg(0,1)-0x80u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x80u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x80u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75786c
{
Step s(m,0x75786c,3);
s.put(0,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x75786f
{
Step s(m,0x75786f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757876;
}
// guest 0x757871
{
Step s(m,0x757871,3);
s.set_flag(512,less(s.reg(0,4),0x40u,32));
s.set_flag(516,((s.reg(0,4)^0x40u^(s.reg(0,4)-0x40u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x40u,32));
s.put(0,4,sub(s.reg(0,4),0x40u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757874
{
Step s(m,0x757874,2);
s.retire();
goto L757879;
}
L757876:
// guest 0x757876
{
Step s(m,0x757876,3);
s.set_flag(512,less(s.reg(0,4),0x41u,32));
s.set_flag(516,((s.reg(0,4)^0x41u^(s.reg(0,4)-0x41u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x41u,32));
s.put(0,4,sub(s.reg(0,4),0x41u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L757879:
// guest 0x757879
{
Step s(m,0x757879,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75787b
{
Step s(m,0x75787b,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x75787f
{
Step s(m,0x75787f,5);
s.set_flag(512,less(s.reg(4,2),0xf0u,16));
s.set_flag(516,((s.reg(4,2)^0xf0u^(s.reg(4,2)-0xf0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),0xf0u,16));
s.put(4,2,sub(s.reg(4,2),0xf0u,16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757884
{
Step s(m,0x757884,5);
[[maybe_unused]] const Word t0=sext(s.reg(4,2),16,32);
[[maybe_unused]] const Word t1=sext(0xbcu,16,32);
[[maybe_unused]] const Word t2=mul(t0,t1,32);
s.put(4,2,subpiece(t2,0x0u,16));
[[maybe_unused]] const Word t4=subpiece(t2,0x2u,16);
[[maybe_unused]] const Word t5=sext(s.reg(4,2),16,32);
s.set_flag(512,not_equal(t5,t2,32));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x757889
{
Step s(m,0x757889,3);
s.set_flag(512,carry(s.reg(4,2),s.reg(0,2),16));
s.set_flag(516,((s.reg(4,2)^s.reg(0,2)^(s.reg(4,2)+s.reg(0,2)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,2),s.reg(0,2),16));
s.put(4,2,add(s.reg(4,2),s.reg(0,2),16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75788c
{
Step s(m,0x75788c,5);
s.set_flag(512,less(s.reg(4,2),0x2000u,16));
s.set_flag(516,((s.reg(4,2)^0x2000u^(s.reg(4,2)-0x2000u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),0x2000u,16));
s.put(4,2,sub(s.reg(4,2),0x2000u,16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757891
{
Step s(m,0x757891,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
L757894:
// guest 0x757894
{
Step s(m,0x757894,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757898
{
Step s(m,0x757898,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x75789c
{
Step s(m,0x75789c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75789f
{
Step s(m,0x75789f,3);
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
// guest 0x7578a2
{
Step s(m,0x7578a2,5);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1-0x1u))>>4)&1);
s.set_flag(523,sborrow(t1,0x1u,32));
[[maybe_unused]] const Word t4=sub(t1,0x1u,32);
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
L7578a7:
// guest 0x7578a7
{
Step s(m,0x7578a7,2);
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
// guest 0x7578a9
{
Step s(m,0x7578a9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7578ad
{
Step s(m,0x7578ad,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L7576c0;
}
L7578b3:
// guest 0x7578b3
{
Step s(m,0x7578b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7578b4
{
Step s(m,0x7578b4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7578b5
{
Step s(m,0x7578b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7578b6
{
Step s(m,0x7578b6,2);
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
// guest 0x7578b8
{
Step s(m,0x7578b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7578b9
{
Step s(m,0x7578b9,1);
return s.ret(0);
}
L7578ba:
// guest 0x7578ba
{
Step s(m,0x7578ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7578bb
{
Step s(m,0x7578bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7578bc
{
Step s(m,0x7578bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7578bd
{
Step s(m,0x7578bd,3);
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
// guest 0x7578c0
{
Step s(m,0x7578c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7578c1
{
Step s(m,0x7578c1,1);
return s.ret(0);
}
L7578c2:
// guest 0x7578c2
{
Step s(m,0x7578c2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7578c3
{
Step s(m,0x7578c3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7578c4
{
Step s(m,0x7578c4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7578c5
{
Step s(m,0x7578c5,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x7578ca
{
Step s(m,0x7578ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7578cb
{
Step s(m,0x7578cb,1);
return s.ret(0);
}
}
Transfer fn_757d60(Machine& m,u32 pc){
switch(pc){
case 0x757d60:goto L757d60;
default: throw Fault{Stop::unknown_pc,pc};
}
L757d60:
// guest 0x757d60
{
Step s(m,0x757d60,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757d61
{
Step s(m,0x757d61,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757d62
{
Step s(m,0x757d62,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757d63
{
Step s(m,0x757d63,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x757d67
{
Step s(m,0x757d67,2);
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
// guest 0x757d69
{
Step s(m,0x757d69,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x757d6a
{
Step s(m,0x757d6a,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7581be;
}
// guest 0x757d70
{
Step s(m,0x757d70,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x757d74
{
Step s(m,0x757d74,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x757d78
{
Step s(m,0x757d78,2);
s.retire();
goto L757d80;
}
L757d80:
// guest 0x757d80
{
Step s(m,0x757d80,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x757d82
{
Step s(m,0x757d82,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x757d84
{
Step s(m,0x757d84,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x757d89
{
Step s(m,0x757d89,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x757d8d
{
Step s(m,0x757d8d,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581c5;
}
// guest 0x757d93
{
Step s(m,0x757d93,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x80u,8));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,8));
[[maybe_unused]] const Word t3=sub(t0,0x80u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757d96
{
Step s(m,0x757d96,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757db5;
}
// guest 0x757d98
{
Step s(m,0x757d98,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x757d9a
{
Step s(m,0x757d9a,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x757d9e
{
Step s(m,0x757d9e,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x757da1
{
Step s(m,0x757da1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,s.reg(20,4),32));
s.set_flag(516,((t0^s.reg(20,4)^(t0+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(20,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(20,4),32);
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
// guest 0x757da3
{
Step s(m,0x757da3,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757da6
{
Step s(m,0x757da6,2);
s.set_flag(512,less(s.reg(24,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(20,4)^(s.reg(24,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(20,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757da8
{
Step s(m,0x757da8,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x757dac
{
Step s(m,0x757dac,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x757db0
{
Step s(m,0x757db0,5);
s.retire();
goto L7581b2;
}
L757db5:
// guest 0x757db5
{
Step s(m,0x757db5,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x8eu,8));
s.set_flag(516,((t0^0x8eu^(t0-0x8eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x8eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x8eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757db8
{
Step s(m,0x757db8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757df8;
}
// guest 0x757dba
{
Step s(m,0x757dba,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x757dbd
{
Step s(m,0x757dbd,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581cd;
}
// guest 0x757dc3
{
Step s(m,0x757dc3,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x757dc6
{
Step s(m,0x757dc6,2);
s.put(4,1,s.reg(8,1));
s.retire();
}
// guest 0x757dc8
{
Step s(m,0x757dc8,3);
s.set_flag(512,carry(s.reg(4,1),0x5fu,8));
s.set_flag(516,((s.reg(4,1)^0x5fu^(s.reg(4,1)+0x5fu))>>4)&1);
s.set_flag(523,scarry(s.reg(4,1),0x5fu,8));
s.put(4,1,add(s.reg(4,1),0x5fu,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757dcb
{
Step s(m,0x757dcb,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x3eu,8));
s.set_flag(516,((t0^0x3eu^(t0-0x3eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x3eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757dce
{
Step s(m,0x757dce,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x757dd4
{
Step s(m,0x757dd4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757dd6
{
Step s(m,0x757dd6,4);
s.put(8,2,zext(s.reg(8,1),8,16));
s.retire();
}
// guest 0x757dda
{
Step s(m,0x757dda,5);
s.set_flag(512,less(s.reg(8,2),0x140u,16));
s.set_flag(516,((s.reg(8,2)^0x140u^(s.reg(8,2)-0x140u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,2),0x140u,16));
s.put(8,2,sub(s.reg(8,2),0x140u,16));
s.set_flag(519,sless(s.reg(8,2),0x0u,16));
s.set_flag(518,equal(s.reg(8,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757ddf
{
Step s(m,0x757ddf,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x757de2
{
Step s(m,0x757de2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757de5
{
Step s(m,0x757de5,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757de8
{
Step s(m,0x757de8,3);
s.set_flag(512,less(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)-0x2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x2u,32));
s.put(24,4,sub(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757deb
{
Step s(m,0x757deb,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x757def
{
Step s(m,0x757def,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x757df3
{
Step s(m,0x757df3,5);
s.retire();
goto L7581b2;
}
L757df8:
// guest 0x757df8
{
Step s(m,0x757df8,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x8fu,8));
s.set_flag(516,((t0^0x8fu^(t0-0x8fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x8fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x8fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757dfb
{
Step s(m,0x757dfb,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757f6a;
}
// guest 0x757e01
{
Step s(m,0x757e01,3);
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
// guest 0x757e04
{
Step s(m,0x757e04,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581cd;
}
// guest 0x757e0a
{
Step s(m,0x757e0a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x757e0d
{
Step s(m,0x757e0d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x757e10
{
Step s(m,0x757e10,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,1,bit_xor(s.reg(4,1),0x80u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757e13
{
Step s(m,0x757e13,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,1,bit_xor(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757e16
{
Step s(m,0x757e16,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x7d0u,32));
s.set_flag(516,((t2^0x7d0u^(t2-0x7d0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x7d0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x7d0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757e1e
{
Step s(m,0x757e1e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757e45;
}
// guest 0x757e20
{
Step s(m,0x757e20,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x7du,8));
s.set_flag(516,((t0^0x7du^(t0-0x7du))>>4)&1);
s.set_flag(523,sborrow(t0,0x7du,8));
[[maybe_unused]] const Word t3=sub(t0,0x7du,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757e23
{
Step s(m,0x757e23,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757e45;
}
// guest 0x757e25
{
Step s(m,0x757e25,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x3bu,8));
s.set_flag(516,((t0^0x3bu^(t0-0x3bu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3bu,8));
[[maybe_unused]] const Word t3=sub(t0,0x3bu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757e28
{
Step s(m,0x757e28,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757e45;
}
// guest 0x757e2a
{
Step s(m,0x757e2a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x757e2c
{
Step s(m,0x757e2c,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x3u,32));
s.set_flag(516,((t1^0x3u^(t1-0x3u))>>4)&1);
s.set_flag(523,sborrow(t1,0x3u,32));
[[maybe_unused]] const Word t4=sub(t1,0x3u,32);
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
// guest 0x757e31
{
Step s(m,0x757e31,5);
[[maybe_unused]] const Word t0=0x9b1du;
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x757e36
{
Step s(m,0x757e36,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x757e39
{
Step s(m,0x757e39,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757e3c
{
Step s(m,0x757e3c,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x757e40
{
Step s(m,0x757e40,5);
s.retire();
goto L7581b2;
}
L757e45:
// guest 0x757e45
{
Step s(m,0x757e45,3);
s.put(24,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757e48
{
Step s(m,0x757e48,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757e4a
{
Step s(m,0x757e4a,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757e4c
{
Step s(m,0x757e4c,7);
[[maybe_unused]] const Word t0=add(0x92b748u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(20,4,t3);
s.retire();
}
// guest 0x757e53
{
Step s(m,0x757e53,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757e55
{
Step s(m,0x757e55,2);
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
// guest 0x757e57
{
Step s(m,0x757e57,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757e8a;
}
// guest 0x757e59
{
Step s(m,0x757e59,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x92b74cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x757e5f
{
Step s(m,0x757e5f,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757e61
{
Step s(m,0x757e61,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757e8a;
}
// guest 0x757e63
{
Step s(m,0x757e63,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x92b74du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757e69
{
Step s(m,0x757e69,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757e8a;
}
// guest 0x757e6b
{
Step s(m,0x757e6b,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757e6e
{
Step s(m,0x757e6e,3);
s.put(12,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x757e71
{
Step s(m,0x757e71,2);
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
// guest 0x757e73
{
Step s(m,0x757e73,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757e75
{
Step s(m,0x757e75,5);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,2,t2);
s.retire();
}
// guest 0x757e7a
{
Step s(m,0x757e7a,3);
[[maybe_unused]] const Word t0=s.reg(12,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x757e7d
{
Step s(m,0x757e7d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757e7f
{
Step s(m,0x757e7f,5);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x757e84
{
Step s(m,0x757e84,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757f51;
}
L757e8a:
// guest 0x757e8a
{
Step s(m,0x757e8a,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x93b730u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x757e90
{
Step s(m,0x757e90,2);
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
// guest 0x757e92
{
Step s(m,0x757e92,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757f0b;
}
// guest 0x757e94
{
Step s(m,0x757e94,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x93b734u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x757e9a
{
Step s(m,0x757e9a,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757e9c
{
Step s(m,0x757e9c,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757f0b;
}
// guest 0x757e9e
{
Step s(m,0x757e9e,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x93b735u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757ea4
{
Step s(m,0x757ea4,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757f0b;
}
// guest 0x757ea6
{
Step s(m,0x757ea6,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757ea9
{
Step s(m,0x757ea9,3);
s.put(20,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x757eac
{
Step s(m,0x757eac,2);
s.set_flag(512,less(s.reg(20,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(4,4)^(s.reg(20,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(4,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757eae
{
Step s(m,0x757eae,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,4,zext(t2,16,32));
s.retire();
}
// guest 0x757eb2
{
Step s(m,0x757eb2,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xfffeu,32));
s.set_flag(516,((t0^0xfffeu^(t0-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t0,0xfffeu,32));
[[maybe_unused]] const Word t3=sub(t0,0xfffeu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757eb8
{
Step s(m,0x757eb8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757f0b;
}
// guest 0x757eba
{
Step s(m,0x757eba,5);
s.put(8,4,0x2u);
s.retire();
}
// guest 0x757ebf
{
Step s(m,0x757ebf,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x757ec3
{
Step s(m,0x757ec3,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581c5;
}
// guest 0x757ec9
{
Step s(m,0x757ec9,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x757ecb
{
Step s(m,0x757ecb,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x757ecf
{
Step s(m,0x757ecf,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x757ed1
{
Step s(m,0x757ed1,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),0x20000u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757ed7
{
Step s(m,0x757ed7,6);
s.set_flag(512,less(s.reg(24,4),0x10000u,32));
s.set_flag(516,((s.reg(24,4)^0x10000u^(s.reg(24,4)-0x10000u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x10000u,32));
s.put(24,4,sub(s.reg(24,4),0x10000u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757edd
{
Step s(m,0x757edd,3);
[[maybe_unused]] const Word t0=bit_and(0xau,0x1fu,32);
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
// guest 0x757ee0
{
Step s(m,0x757ee0,6);
s.set_flag(512,less(s.reg(24,4),0x2800u,32));
s.set_flag(516,((s.reg(24,4)^0x2800u^(s.reg(24,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x2800u,32));
s.put(24,4,sub(s.reg(24,4),0x2800u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757ee6
{
Step s(m,0x757ee6,3);
[[maybe_unused]] const Word t0=s.reg(24,2);
s.store(s.reg(12,4),2,t0);
s.retire();
}
// guest 0x757ee9
{
Step s(m,0x757ee9,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x757eeb
{
Step s(m,0x757eeb,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0x3ffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757ef1
{
Step s(m,0x757ef1,6);
s.set_flag(512,less(s.reg(4,4),0x2400u,32));
s.set_flag(516,((s.reg(4,4)^0x2400u^(s.reg(4,4)-0x2400u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x2400u,32));
s.put(4,4,sub(s.reg(4,4),0x2400u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757ef7
{
Step s(m,0x757ef7,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x757efb
{
Step s(m,0x757efb,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x4u,32));
s.set_flag(516,((t0^0x4u^(t0+0x4u))>>4)&1);
s.set_flag(523,scarry(t0,0x4u,32));
[[maybe_unused]] const Word t3=add(t0,0x4u,32);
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
// guest 0x757efe
{
Step s(m,0x757efe,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x757f01
{
Step s(m,0x757f01,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x3u,32));
s.set_flag(516,((t1^0x3u^(t1-0x3u))>>4)&1);
s.set_flag(523,sborrow(t1,0x3u,32));
[[maybe_unused]] const Word t4=sub(t1,0x3u,32);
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
// guest 0x757f06
{
Step s(m,0x757f06,5);
s.retire();
goto L7581b2;
}
L757f0b:
// guest 0x757f0b
{
Step s(m,0x757f0b,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x916bd8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x757f11
{
Step s(m,0x757f11,2);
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
// guest 0x757f13
{
Step s(m,0x757f13,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581e1;
}
// guest 0x757f19
{
Step s(m,0x757f19,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x916bdcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x757f1f
{
Step s(m,0x757f1f,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757f21
{
Step s(m,0x757f21,6);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7581e1;
}
// guest 0x757f27
{
Step s(m,0x757f27,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x916bddu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757f2d
{
Step s(m,0x757f2d,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7581e1;
}
// guest 0x757f33
{
Step s(m,0x757f33,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757f36
{
Step s(m,0x757f36,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x757f39
{
Step s(m,0x757f39,2);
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
// guest 0x757f3b
{
Step s(m,0x757f3b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757f3d
{
Step s(m,0x757f3d,4);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(8,2,t2);
s.retire();
}
// guest 0x757f41
{
Step s(m,0x757f41,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x757f44
{
Step s(m,0x757f44,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757f46
{
Step s(m,0x757f46,5);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x757f4b
{
Step s(m,0x757f4b,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581e1;
}
L757f51:
// guest 0x757f51
{
Step s(m,0x757f51,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x757f54
{
Step s(m,0x757f54,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x3u,32));
s.set_flag(516,((t1^0x3u^(t1-0x3u))>>4)&1);
s.set_flag(523,sborrow(t1,0x3u,32));
[[maybe_unused]] const Word t4=sub(t1,0x3u,32);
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
// guest 0x757f59
{
Step s(m,0x757f59,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x757f5c
{
Step s(m,0x757f5c,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x757f61
{
Step s(m,0x757f61,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x757f65
{
Step s(m,0x757f65,5);
s.retire();
goto L7581b2;
}
L757f6a:
// guest 0x757f6a
{
Step s(m,0x757f6a,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x757f6d
{
Step s(m,0x757f6d,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581cd;
}
// guest 0x757f73
{
Step s(m,0x757f73,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x757f76
{
Step s(m,0x757f76,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,1,bit_xor(s.reg(4,1),0x80u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757f79
{
Step s(m,0x757f79,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,1,bit_xor(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x757f7c
{
Step s(m,0x757f7c,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x7d0u,32));
s.set_flag(516,((t2^0x7d0u^(t2-0x7d0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x7d0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x7d0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757f84
{
Step s(m,0x757f84,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758089;
}
// guest 0x757f8a
{
Step s(m,0x757f8a,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x2eu,8));
s.set_flag(516,((t0^0x2eu^(t0-0x2eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x2eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x2eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757f8d
{
Step s(m,0x757f8d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757f94;
}
// guest 0x757f8f
{
Step s(m,0x757f8f,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x21u,8));
s.set_flag(516,((t0^0x21u^(t0-0x21u))>>4)&1);
s.set_flag(523,sborrow(t0,0x21u,8));
[[maybe_unused]] const Word t3=sub(t0,0x21u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757f92
{
Step s(m,0x757f92,2);
s.retire();
goto L757fae;
}
L757f94:
// guest 0x757f94
{
Step s(m,0x757f94,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x2fu,8));
s.set_flag(516,((t0^0x2fu^(t0-0x2fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x2fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x2fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757f97
{
Step s(m,0x757f97,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757fab;
}
// guest 0x757f99
{
Step s(m,0x757f99,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x4fu,8));
s.set_flag(516,((t0^0x4fu^(t0-0x4fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x4fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x4fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757f9c
{
Step s(m,0x757f9c,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758054;
}
// guest 0x757fa2
{
Step s(m,0x757fa2,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x54u,8));
s.set_flag(516,((t0^0x54u^(t0-0x54u))>>4)&1);
s.set_flag(523,sborrow(t0,0x54u,8));
[[maybe_unused]] const Word t3=sub(t0,0x54u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
L757fa5:
// guest 0x757fa5
{
Step s(m,0x757fa5,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
L757fab:
// guest 0x757fab
{
Step s(m,0x757fab,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7eu,8));
s.set_flag(516,((t0^0x7eu^(t0-0x7eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x7eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x7eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
L757fae:
// guest 0x757fae
{
Step s(m,0x757fae,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
L757fb4:
// guest 0x757fb4
{
Step s(m,0x757fb4,3);
s.put(24,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757fb7
{
Step s(m,0x757fb7,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757fb9
{
Step s(m,0x757fb9,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757fbb
{
Step s(m,0x757fbb,7);
[[maybe_unused]] const Word t0=add(0x913390u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(20,4,t3);
s.retire();
}
// guest 0x757fc2
{
Step s(m,0x757fc2,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x757fc4
{
Step s(m,0x757fc4,2);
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
// guest 0x757fc6
{
Step s(m,0x757fc6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L757ff5;
}
// guest 0x757fc8
{
Step s(m,0x757fc8,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x913394u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x757fce
{
Step s(m,0x757fce,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x757fd0
{
Step s(m,0x757fd0,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L757ff5;
}
// guest 0x757fd2
{
Step s(m,0x757fd2,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x913395u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x757fd8
{
Step s(m,0x757fd8,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L757ff5;
}
// guest 0x757fda
{
Step s(m,0x757fda,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x757fdd
{
Step s(m,0x757fdd,3);
s.put(12,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x757fe0
{
Step s(m,0x757fe0,2);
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
// guest 0x757fe2
{
Step s(m,0x757fe2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757fe4
{
Step s(m,0x757fe4,5);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,2,t2);
s.retire();
}
// guest 0x757fe9
{
Step s(m,0x757fe9,3);
[[maybe_unused]] const Word t0=s.reg(12,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x757fec
{
Step s(m,0x757fec,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x757fee
{
Step s(m,0x757fee,5);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x757ff3
{
Step s(m,0x757ff3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75803b;
}
L757ff5:
// guest 0x757ff5
{
Step s(m,0x757ff5,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x929c50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x757ffb
{
Step s(m,0x757ffb,2);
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
// guest 0x757ffd
{
Step s(m,0x757ffd,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7580df;
}
// guest 0x758003
{
Step s(m,0x758003,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x929c54u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x758009
{
Step s(m,0x758009,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75800b
{
Step s(m,0x75800b,6);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7580df;
}
// guest 0x758011
{
Step s(m,0x758011,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x929c55u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x758017
{
Step s(m,0x758017,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7580df;
}
// guest 0x75801d
{
Step s(m,0x75801d,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x758020
{
Step s(m,0x758020,3);
s.put(20,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x758023
{
Step s(m,0x758023,2);
s.set_flag(512,less(s.reg(20,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(4,4)^(s.reg(20,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(4,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758025
{
Step s(m,0x758025,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758027
{
Step s(m,0x758027,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,2,t2);
s.retire();
}
// guest 0x75802b
{
Step s(m,0x75802b,3);
[[maybe_unused]] const Word t0=s.reg(12,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x75802e
{
Step s(m,0x75802e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758030
{
Step s(m,0x758030,5);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x758035
{
Step s(m,0x758035,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7580df;
}
L75803b:
// guest 0x75803b
{
Step s(m,0x75803b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75803e
{
Step s(m,0x75803e,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1-0x2u))>>4)&1);
s.set_flag(523,sborrow(t1,0x2u,32));
[[maybe_unused]] const Word t4=sub(t1,0x2u,32);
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
// guest 0x758043
{
Step s(m,0x758043,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x758046
{
Step s(m,0x758046,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x75804b
{
Step s(m,0x75804b,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x75804f
{
Step s(m,0x75804f,5);
s.retire();
goto L7581b2;
}
L758054:
// guest 0x758054
{
Step s(m,0x758054,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x74u,8));
s.set_flag(516,((t0^0x74u^(t0-0x74u))>>4)&1);
s.set_flag(523,sborrow(t0,0x74u,8));
[[maybe_unused]] const Word t3=sub(t0,0x74u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758057
{
Step s(m,0x758057,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758061;
}
// guest 0x758059
{
Step s(m,0x758059,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x27u,8));
s.set_flag(516,((t0^0x27u^(t0-0x27u))>>4)&1);
s.set_flag(523,sborrow(t0,0x27u,8));
[[maybe_unused]] const Word t3=sub(t0,0x27u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75805c
{
Step s(m,0x75805c,5);
s.retire();
goto L757fae;
}
L758061:
// guest 0x758061
{
Step s(m,0x758061,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x7eu,8));
s.set_flag(516,((t0^0x7eu^(t0-0x7eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x7eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x7eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758064
{
Step s(m,0x758064,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758089;
}
// guest 0x758066
{
Step s(m,0x758066,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7au,8));
s.set_flag(516,((t0^0x7au^(t0-0x7au))>>4)&1);
s.set_flag(523,sborrow(t0,0x7au,8));
[[maybe_unused]] const Word t3=sub(t0,0x7au,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758069
{
Step s(m,0x758069,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x75806f
{
Step s(m,0x75806f,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7bu,8));
s.set_flag(516,((t0^0x7bu^(t0-0x7bu))>>4)&1);
s.set_flag(523,sborrow(t0,0x7bu,8));
[[maybe_unused]] const Word t3=sub(t0,0x7bu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758072
{
Step s(m,0x758072,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x758078
{
Step s(m,0x758078,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7cu,8));
s.set_flag(516,((t0^0x7cu^(t0-0x7cu))>>4)&1);
s.set_flag(523,sborrow(t0,0x7cu,8));
[[maybe_unused]] const Word t3=sub(t0,0x7cu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75807b
{
Step s(m,0x75807b,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x758081
{
Step s(m,0x758081,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x7du,8));
s.set_flag(516,((t0^0x7du^(t0-0x7du))>>4)&1);
s.set_flag(523,sborrow(t0,0x7du,8));
[[maybe_unused]] const Word t3=sub(t0,0x7du,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758084
{
Step s(m,0x758084,5);
s.retire();
goto L757fa5;
}
L758089:
// guest 0x758089
{
Step s(m,0x758089,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x21u,8));
s.set_flag(516,((t0^0x21u^(t0-0x21u))>>4)&1);
s.set_flag(523,sborrow(t0,0x21u,8));
[[maybe_unused]] const Word t3=sub(t0,0x21u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75808c
{
Step s(m,0x75808c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7580b2;
}
// guest 0x75808e
{
Step s(m,0x75808e,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x40u,8));
s.set_flag(516,((t0^0x40u^(t0-0x40u))>>4)&1);
s.set_flag(523,sborrow(t0,0x40u,8));
[[maybe_unused]] const Word t3=sub(t0,0x40u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758091
{
Step s(m,0x758091,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757fb4;
}
// guest 0x758097
{
Step s(m,0x758097,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x758099
{
Step s(m,0x758099,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1-0x2u))>>4)&1);
s.set_flag(523,sborrow(t1,0x2u,32));
[[maybe_unused]] const Word t4=sub(t1,0x2u,32);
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
// guest 0x75809e
{
Step s(m,0x75809e,5);
[[maybe_unused]] const Word t0=0xff3cu;
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x7580a3
{
Step s(m,0x7580a3,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7580a6
{
Step s(m,0x7580a6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7580a9
{
Step s(m,0x7580a9,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x7580ad
{
Step s(m,0x7580ad,5);
s.retire();
goto L7581b2;
}
L7580b2:
// guest 0x7580b2
{
Step s(m,0x7580b2,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x22u,8));
s.set_flag(516,((t0^0x22u^(t0-0x22u))>>4)&1);
s.set_flag(523,sborrow(t0,0x22u,8));
[[maybe_unused]] const Word t3=sub(t0,0x22u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7580b5
{
Step s(m,0x7580b5,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757fb4;
}
// guest 0x7580bb
{
Step s(m,0x7580bb,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x32u,8));
s.set_flag(516,((t0^0x32u^(t0-0x32u))>>4)&1);
s.set_flag(523,sborrow(t0,0x32u,8));
[[maybe_unused]] const Word t3=sub(t0,0x32u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7580be
{
Step s(m,0x7580be,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L757fb4;
}
// guest 0x7580c4
{
Step s(m,0x7580c4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7580c6
{
Step s(m,0x7580c6,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1-0x2u))>>4)&1);
s.set_flag(523,sborrow(t1,0x2u,32));
[[maybe_unused]] const Word t4=sub(t1,0x2u,32);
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
// guest 0x7580cb
{
Step s(m,0x7580cb,5);
[[maybe_unused]] const Word t0=0xff5eu;
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x7580d0
{
Step s(m,0x7580d0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7580d3
{
Step s(m,0x7580d3,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7580d6
{
Step s(m,0x7580d6,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x7580da
{
Step s(m,0x7580da,5);
s.retire();
goto L7581b2;
}
L7580df:
// guest 0x7580df
{
Step s(m,0x7580df,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x939f20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7580e5
{
Step s(m,0x7580e5,2);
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
// guest 0x7580e7
{
Step s(m,0x7580e7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75815b;
}
// guest 0x7580e9
{
Step s(m,0x7580e9,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x939f24u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x7580ef
{
Step s(m,0x7580ef,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7580f1
{
Step s(m,0x7580f1,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L75815b;
}
// guest 0x7580f3
{
Step s(m,0x7580f3,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x939f25u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7580f9
{
Step s(m,0x7580f9,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75815b;
}
// guest 0x7580fb
{
Step s(m,0x7580fb,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x7580fe
{
Step s(m,0x7580fe,3);
s.put(20,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x758101
{
Step s(m,0x758101,2);
s.set_flag(512,less(s.reg(20,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(4,4)^(s.reg(20,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),s.reg(4,4),32));
s.put(20,4,sub(s.reg(20,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758103
{
Step s(m,0x758103,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,4,zext(t2,16,32));
s.retire();
}
// guest 0x758107
{
Step s(m,0x758107,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xfffeu,32));
s.set_flag(516,((t0^0xfffeu^(t0-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t0,0xfffeu,32));
[[maybe_unused]] const Word t3=sub(t0,0xfffeu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75810d
{
Step s(m,0x75810d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75815b;
}
// guest 0x75810f
{
Step s(m,0x75810f,5);
s.put(8,4,0x2u);
s.retire();
}
// guest 0x758114
{
Step s(m,0x758114,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x758118
{
Step s(m,0x758118,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581c5;
}
// guest 0x75811e
{
Step s(m,0x75811e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x758120
{
Step s(m,0x758120,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x758124
{
Step s(m,0x758124,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x758126
{
Step s(m,0x758126,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),0x20000u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75812c
{
Step s(m,0x75812c,6);
s.set_flag(512,less(s.reg(24,4),0x10000u,32));
s.set_flag(516,((s.reg(24,4)^0x10000u^(s.reg(24,4)-0x10000u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x10000u,32));
s.put(24,4,sub(s.reg(24,4),0x10000u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758132
{
Step s(m,0x758132,3);
[[maybe_unused]] const Word t0=bit_and(0xau,0x1fu,32);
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
// guest 0x758135
{
Step s(m,0x758135,6);
s.set_flag(512,less(s.reg(24,4),0x2800u,32));
s.set_flag(516,((s.reg(24,4)^0x2800u^(s.reg(24,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x2800u,32));
s.put(24,4,sub(s.reg(24,4),0x2800u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75813b
{
Step s(m,0x75813b,3);
[[maybe_unused]] const Word t0=s.reg(24,2);
s.store(s.reg(12,4),2,t0);
s.retire();
}
// guest 0x75813e
{
Step s(m,0x75813e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x758140
{
Step s(m,0x758140,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0x3ffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x758146
{
Step s(m,0x758146,6);
s.set_flag(512,less(s.reg(4,4),0x2400u,32));
s.set_flag(516,((s.reg(4,4)^0x2400u^(s.reg(4,4)-0x2400u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x2400u,32));
s.put(4,4,sub(s.reg(4,4),0x2400u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75814c
{
Step s(m,0x75814c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x758150
{
Step s(m,0x758150,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x4u,32));
s.set_flag(516,((t0^0x4u^(t0+0x4u))>>4)&1);
s.set_flag(523,scarry(t0,0x4u,32));
[[maybe_unused]] const Word t3=add(t0,0x4u,32);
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
// guest 0x758153
{
Step s(m,0x758153,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x758155
{
Step s(m,0x758155,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x758159
{
Step s(m,0x758159,2);
s.retire();
goto L7581b2;
}
L75815b:
// guest 0x75815b
{
Step s(m,0x75815b,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x940ca0u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x758161
{
Step s(m,0x758161,2);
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
// guest 0x758163
{
Step s(m,0x758163,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x758165
{
Step s(m,0x758165,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x940ca4u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x75816b
{
Step s(m,0x75816b,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75816d
{
Step s(m,0x75816d,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x75816f
{
Step s(m,0x75816f,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x940ca5u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x758175
{
Step s(m,0x758175,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x758177
{
Step s(m,0x758177,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x75817a
{
Step s(m,0x75817a,3);
s.put(8,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x75817d
{
Step s(m,0x75817d,2);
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
// guest 0x75817f
{
Step s(m,0x75817f,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(4,4,t2);
s.retire();
}
// guest 0x758182
{
Step s(m,0x758182,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xfffeu,32));
s.set_flag(516,((t0^0xfffeu^(t0-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t0,0xfffeu,32));
[[maybe_unused]] const Word t3=sub(t0,0xfffeu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758188
{
Step s(m,0x758188,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7581d7;
}
// guest 0x75818a
{
Step s(m,0x75818a,5);
s.put(8,4,0x2u);
s.retire();
}
// guest 0x75818f
{
Step s(m,0x75818f,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x758193
{
Step s(m,0x758193,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7581c5;
}
// guest 0x758195
{
Step s(m,0x758195,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x758197
{
Step s(m,0x758197,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
// guest 0x75819b
{
Step s(m,0x75819b,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x75819d
{
Step s(m,0x75819d,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x7581a0
{
Step s(m,0x7581a0,3);
[[maybe_unused]] const Word t0=s.reg(24,2);
s.store(s.reg(12,4),2,t0);
s.retire();
}
// guest 0x7581a3
{
Step s(m,0x7581a3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x7581a5
{
Step s(m,0x7581a5,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x7581a9
{
Step s(m,0x7581a9,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x7581ab
{
Step s(m,0x7581ab,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x4u,32));
s.set_flag(516,((t0^0x4u^(t0+0x4u))>>4)&1);
s.set_flag(523,scarry(t0,0x4u,32));
[[maybe_unused]] const Word t3=add(t0,0x4u,32);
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
// guest 0x7581ae
{
Step s(m,0x7581ae,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
L7581b2:
// guest 0x7581b2
{
Step s(m,0x7581b2,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7581b6
{
Step s(m,0x7581b6,2);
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
// guest 0x7581b8
{
Step s(m,0x7581b8,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L757d80;
}
L7581be:
// guest 0x7581be
{
Step s(m,0x7581be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7581bf
{
Step s(m,0x7581bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7581c0
{
Step s(m,0x7581c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7581c1
{
Step s(m,0x7581c1,2);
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
// guest 0x7581c3
{
Step s(m,0x7581c3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7581c4
{
Step s(m,0x7581c4,1);
return s.ret(0);
}
L7581c5:
// guest 0x7581c5
{
Step s(m,0x7581c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7581c6
{
Step s(m,0x7581c6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7581c7
{
Step s(m,0x7581c7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7581c8
{
Step s(m,0x7581c8,3);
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
// guest 0x7581cb
{
Step s(m,0x7581cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7581cc
{
Step s(m,0x7581cc,1);
return s.ret(0);
}
L7581cd:
// guest 0x7581cd
{
Step s(m,0x7581cd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7581ce
{
Step s(m,0x7581ce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7581cf
{
Step s(m,0x7581cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7581d0
{
Step s(m,0x7581d0,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x7581d5
{
Step s(m,0x7581d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7581d6
{
Step s(m,0x7581d6,1);
return s.ret(0);
}
L7581d7:
// guest 0x7581d7
{
Step s(m,0x7581d7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7581d8
{
Step s(m,0x7581d8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7581d9
{
Step s(m,0x7581d9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7581da
{
Step s(m,0x7581da,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x7581df
{
Step s(m,0x7581df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7581e0
{
Step s(m,0x7581e0,1);
return s.ret(0);
}
L7581e1:
// guest 0x7581e1
{
Step s(m,0x7581e1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7581e2
{
Step s(m,0x7581e2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7581e3
{
Step s(m,0x7581e3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7581e4
{
Step s(m,0x7581e4,5);
s.put(0,4,0x3u);
s.retire();
}
// guest 0x7581e9
{
Step s(m,0x7581e9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7581ea
{
Step s(m,0x7581ea,1);
return s.ret(0);
}
}
Transfer fn_7581f0(Machine& m,u32 pc){
switch(pc){
case 0x7581f0:goto L7581f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7581f0:
// guest 0x7581f0
{
Step s(m,0x7581f0,3);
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
// guest 0x7581f3
{
Step s(m,0x7581f3,5);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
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
// guest 0x7581f8
{
Step s(m,0x7581f8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7581f9
{
Step s(m,0x7581f9,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7581fa
{
Step s(m,0x7581fa,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7581fb
{
Step s(m,0x7581fb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7581fc
{
Step s(m,0x7581fc,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L758373;
}
// guest 0x758202
{
Step s(m,0x758202,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x758206
{
Step s(m,0x758206,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x75820a
{
Step s(m,0x75820a,4);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x75820e
{
Step s(m,0x75820e,5);
s.put(12,4,0x1u);
s.retire();
}
L758213:
// guest 0x758213
{
Step s(m,0x758213,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758215
{
Step s(m,0x758215,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
s.put(8,4,zext(t0,16,32));
s.retire();
}
// guest 0x758218
{
Step s(m,0x758218,5);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.set_flag(512,less(t0,0x80u,16));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,16));
[[maybe_unused]] const Word t3=sub(t0,0x80u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75821d
{
Step s(m,0x75821d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758230;
}
// guest 0x75821f
{
Step s(m,0x75821f,2);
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
// guest 0x758221
{
Step s(m,0x758221,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x758227
{
Step s(m,0x758227,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758229
{
Step s(m,0x758229,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(4,4),1,t0);
s.retire();
}
// guest 0x75822b
{
Step s(m,0x75822b,5);
s.retire();
goto L75835d;
}
L758230:
// guest 0x758230
{
Step s(m,0x758230,3);
s.put(20,4,zext(s.reg(8,2),16,32));
s.retire();
}
// guest 0x758233
{
Step s(m,0x758233,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x758237
{
Step s(m,0x758237,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.put(20,4,shr(s.reg(20,4),t0,32));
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
// guest 0x75823a
{
Step s(m,0x75823a,2);
s.set_flag(512,carry(s.reg(20,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(20,4)^(s.reg(20,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),s.reg(20,4),32));
s.put(20,4,add(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75823c
{
Step s(m,0x75823c,2);
s.set_flag(512,carry(s.reg(20,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(20,4)^(s.reg(20,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),s.reg(20,4),32));
s.put(20,4,add(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75823e
{
Step s(m,0x75823e,7);
[[maybe_unused]] const Word t0=add(0x921fd8u,s.reg(20,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(4,4,t3);
s.retire();
}
// guest 0x758245
{
Step s(m,0x758245,2);
s.set_flag(512,carry(s.reg(20,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(20,4)^s.reg(20,4)^(s.reg(20,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),s.reg(20,4),32));
s.put(20,4,add(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758247
{
Step s(m,0x758247,2);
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
// guest 0x758249
{
Step s(m,0x758249,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75824d
{
Step s(m,0x75824d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75829c;
}
// guest 0x75824f
{
Step s(m,0x75824f,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x921fdcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x758255
{
Step s(m,0x758255,4);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x758259
{
Step s(m,0x758259,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x75825b
{
Step s(m,0x75825b,4);
s.put(12,2,zext(s.reg(12,1),8,16));
s.retire();
}
// guest 0x75825f
{
Step s(m,0x75825f,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0xffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x758265
{
Step s(m,0x758265,3);
[[maybe_unused]] const Word t0=s.reg(12,2);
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
// guest 0x758268
{
Step s(m,0x758268,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L758297;
}
// guest 0x75826a
{
Step s(m,0x75826a,8);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x921fddu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,2,zext(t1,8,16));
s.retire();
}
// guest 0x758272
{
Step s(m,0x758272,3);
[[maybe_unused]] const Word t0=s.reg(12,2);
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
// guest 0x758275
{
Step s(m,0x758275,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L758297;
}
// guest 0x758277
{
Step s(m,0x758277,5);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,4,zext(t1,8,32));
s.retire();
}
// guest 0x75827c
{
Step s(m,0x75827c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x758280
{
Step s(m,0x758280,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0xffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x758286
{
Step s(m,0x758286,2);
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
// guest 0x758288
{
Step s(m,0x758288,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x75828c
{
Step s(m,0x75828c,4);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,4,zext(t2,16,32));
s.retire();
}
// guest 0x758290
{
Step s(m,0x758290,5);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0xffffu,16));
s.set_flag(516,((t0^0xffffu^(t0-0xffffu))>>4)&1);
s.set_flag(523,sborrow(t0,0xffffu,16));
[[maybe_unused]] const Word t3=sub(t0,0xffffu,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758295
{
Step s(m,0x758295,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7582de;
}
L758297:
// guest 0x758297
{
Step s(m,0x758297,5);
s.put(12,4,0x1u);
s.retire();
}
L75829c:
// guest 0x75829c
{
Step s(m,0x75829c,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x9fu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7582a2
{
Step s(m,0x7582a2,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x3eu,16));
s.set_flag(516,((t0^0x3eu^(t0-0x3eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3eu,16));
[[maybe_unused]] const Word t3=sub(t0,0x3eu,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7582a6
{
Step s(m,0x7582a6,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7582d0;
}
// guest 0x7582a8
{
Step s(m,0x7582a8,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x7582ab
{
Step s(m,0x7582ab,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x7582b1
{
Step s(m,0x7582b1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7582b3
{
Step s(m,0x7582b3,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
// guest 0x7582b7
{
Step s(m,0x7582b7,3);
[[maybe_unused]] const Word t0=0x8eu;
s.store(s.reg(4,4),1,t0);
s.retire();
}
// guest 0x7582ba
{
Step s(m,0x7582ba,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7582bc
{
Step s(m,0x7582bc,3);
s.set_flag(512,carry(s.reg(8,1),0x40u,8));
s.set_flag(516,((s.reg(8,1)^0x40u^(s.reg(8,1)+0x40u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x40u,8));
s.put(8,1,add(s.reg(8,1),0x40u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7582bf
{
Step s(m,0x7582bf,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7582c2
{
Step s(m,0x7582c2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7582c5
{
Step s(m,0x7582c5,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7582c8
{
Step s(m,0x7582c8,3);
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
// guest 0x7582cb
{
Step s(m,0x7582cb,5);
s.retire();
goto L758368;
}
L7582d0:
// guest 0x7582d0
{
Step s(m,0x7582d0,5);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.set_flag(512,less(t0,0xff3cu,16));
s.set_flag(516,((t0^0xff3cu^(t0-0xff3cu))>>4)&1);
s.set_flag(523,sborrow(t0,0xff3cu,16));
[[maybe_unused]] const Word t3=sub(t0,0xff3cu,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7582d5
{
Step s(m,0x7582d5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75833b;
}
// guest 0x7582d7
{
Step s(m,0x7582d7,5);
s.put(4,4,0x2140u);
s.retire();
}
// guest 0x7582dc
{
Step s(m,0x7582dc,2);
s.retire();
goto L7582e3;
}
L7582de:
// guest 0x7582de
{
Step s(m,0x7582de,5);
s.put(12,4,0x1u);
s.retire();
}
L7582e3:
// guest 0x7582e3
{
Step s(m,0x7582e3,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),0x8000u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7582e9
{
Step s(m,0x7582e9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L758315;
}
// guest 0x7582eb
{
Step s(m,0x7582eb,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x7582ee
{
Step s(m,0x7582ee,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x7582f4
{
Step s(m,0x7582f4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7582f6
{
Step s(m,0x7582f6,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
// guest 0x7582fa
{
Step s(m,0x7582fa,3);
[[maybe_unused]] const Word t0=0x8fu;
s.store(s.reg(8,4),1,t0);
s.retire();
}
// guest 0x7582fd
{
Step s(m,0x7582fd,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7582ff
{
Step s(m,0x7582ff,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(5,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x758302
{
Step s(m,0x758302,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x758304
{
Step s(m,0x758304,3);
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
// guest 0x758307
{
Step s(m,0x758307,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75830a
{
Step s(m,0x75830a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75830d
{
Step s(m,0x75830d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x758310
{
Step s(m,0x758310,3);
s.set_flag(512,less(s.reg(28,4),0x3u,32));
s.set_flag(516,((s.reg(28,4)^0x3u^(s.reg(28,4)-0x3u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x3u,32));
s.put(28,4,sub(s.reg(28,4),0x3u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758313
{
Step s(m,0x758313,2);
s.retire();
goto L758368;
}
L758315:
// guest 0x758315
{
Step s(m,0x758315,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x758318
{
Step s(m,0x758318,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x75831a
{
Step s(m,0x75831a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(20,4,t0);
s.retire();
}
// guest 0x75831c
{
Step s(m,0x75831c,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
// guest 0x758320
{
Step s(m,0x758320,2);
s.put(8,1,s.reg(5,1));
s.retire();
}
// guest 0x758322
{
Step s(m,0x758322,3);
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
// guest 0x758325
{
Step s(m,0x758325,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(20,4),1,t0);
s.retire();
}
// guest 0x758328
{
Step s(m,0x758328,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75832a
{
Step s(m,0x75832a,3);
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
// guest 0x75832d
{
Step s(m,0x75832d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x758330
{
Step s(m,0x758330,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x758333
{
Step s(m,0x758333,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x758336
{
Step s(m,0x758336,3);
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
// guest 0x758339
{
Step s(m,0x758339,2);
s.retire();
goto L758368;
}
L75833b:
// guest 0x75833b
{
Step s(m,0x75833b,5);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.set_flag(512,less(t0,0xa5u,16));
s.set_flag(516,((t0^0xa5u^(t0-0xa5u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa5u,16));
[[maybe_unused]] const Word t3=sub(t0,0xa5u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758340
{
Step s(m,0x758340,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75834d;
}
// guest 0x758342
{
Step s(m,0x758342,2);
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
// guest 0x758344
{
Step s(m,0x758344,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x758346
{
Step s(m,0x758346,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758348
{
Step s(m,0x758348,3);
[[maybe_unused]] const Word t0=0x5cu;
s.store(s.reg(4,4),1,t0);
s.retire();
}
// guest 0x75834b
{
Step s(m,0x75834b,2);
s.retire();
goto L75835d;
}
L75834d:
// guest 0x75834d
{
Step s(m,0x75834d,5);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.set_flag(512,less(t0,0x203eu,16));
s.set_flag(516,((t0^0x203eu^(t0-0x203eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x203eu,16));
[[maybe_unused]] const Word t3=sub(t0,0x203eu,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758352
{
Step s(m,0x758352,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L758388;
}
// guest 0x758354
{
Step s(m,0x758354,2);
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
// guest 0x758356
{
Step s(m,0x758356,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75837d;
}
// guest 0x758358
{
Step s(m,0x758358,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75835a
{
Step s(m,0x75835a,3);
[[maybe_unused]] const Word t0=0x7eu;
s.store(s.reg(8,4),1,t0);
s.retire();
}
L75835d:
// guest 0x75835d
{
Step s(m,0x75835d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x758360
{
Step s(m,0x758360,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
// guest 0x758364
{
Step s(m,0x758364,2);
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
// guest 0x758366
{
Step s(m,0x758366,2);
s.set_flag(512,less(s.reg(28,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(12,4)^(s.reg(28,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(12,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L758368:
// guest 0x758368
{
Step s(m,0x758368,5);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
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
// guest 0x75836d
{
Step s(m,0x75836d,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L758213;
}
L758373:
// guest 0x758373
{
Step s(m,0x758373,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x758374
{
Step s(m,0x758374,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x758375
{
Step s(m,0x758375,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x758376
{
Step s(m,0x758376,2);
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
// guest 0x758378
{
Step s(m,0x758378,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x758379
{
Step s(m,0x758379,3);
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
// guest 0x75837c
{
Step s(m,0x75837c,1);
return s.ret(0);
}
L75837d:
// guest 0x75837d
{
Step s(m,0x75837d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75837e
{
Step s(m,0x75837e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75837f
{
Step s(m,0x75837f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x758380
{
Step s(m,0x758380,3);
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
// guest 0x758383
{
Step s(m,0x758383,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x758384
{
Step s(m,0x758384,3);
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
// guest 0x758387
{
Step s(m,0x758387,1);
return s.ret(0);
}
L758388:
// guest 0x758388
{
Step s(m,0x758388,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x758389
{
Step s(m,0x758389,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75838a
{
Step s(m,0x75838a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75838b
{
Step s(m,0x75838b,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x75838d
{
Step s(m,0x75838d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75838e
{
Step s(m,0x75838e,3);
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
// guest 0x758391
{
Step s(m,0x758391,1);
return s.ret(0);
}
}
Transfer fn_7583a0(Machine& m,u32 pc){
switch(pc){
case 0x7583a0:goto L7583a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7583a0:
// guest 0x7583a0
{
Step s(m,0x7583a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7583a1
{
Step s(m,0x7583a1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7583a2
{
Step s(m,0x7583a2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7583a3
{
Step s(m,0x7583a3,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7583a7
{
Step s(m,0x7583a7,2);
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
// guest 0x7583a9
{
Step s(m,0x7583a9,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7583aa
{
Step s(m,0x7583aa,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L758542;
}
// guest 0x7583b0
{
Step s(m,0x7583b0,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7583b4
{
Step s(m,0x7583b4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7583b8
{
Step s(m,0x7583b8,2);
s.retire();
goto L7583c0;
}
L7583c0:
// guest 0x7583c0
{
Step s(m,0x7583c0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7583c2
{
Step s(m,0x7583c2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x7583c4
{
Step s(m,0x7583c4,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x7583c9
{
Step s(m,0x7583c9,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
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
// guest 0x7583cd
{
Step s(m,0x7583cd,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L758549;
}
// guest 0x7583d3
{
Step s(m,0x7583d3,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x80u,8));
s.set_flag(516,((t0^0x80u^(t0-0x80u))>>4)&1);
s.set_flag(523,sborrow(t0,0x80u,8));
[[maybe_unused]] const Word t3=sub(t0,0x80u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7583d6
{
Step s(m,0x7583d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7583ea;
}
// guest 0x7583d8
{
Step s(m,0x7583d8,4);
s.put(4,2,zext(s.reg(8,1),8,16));
s.retire();
}
// guest 0x7583dc
{
Step s(m,0x7583dc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7583de
{
Step s(m,0x7583de,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x7583e1
{
Step s(m,0x7583e1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,s.reg(20,4),32));
s.set_flag(516,((t0^s.reg(20,4)^(t0+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(20,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(20,4),32);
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
// guest 0x7583e3
{
Step s(m,0x7583e3,2);
s.set_flag(512,less(s.reg(24,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(20,4)^(s.reg(24,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(20,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7583e5
{
Step s(m,0x7583e5,5);
s.retire();
goto L75852f;
}
L7583ea:
// guest 0x7583ea
{
Step s(m,0x7583ea,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x8eu,8));
s.set_flag(516,((t0^0x8eu^(t0-0x8eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x8eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x8eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7583ed
{
Step s(m,0x7583ed,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75841c;
}
// guest 0x7583ef
{
Step s(m,0x7583ef,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x7583f2
{
Step s(m,0x7583f2,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L758551;
}
// guest 0x7583f8
{
Step s(m,0x7583f8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x7583fb
{
Step s(m,0x7583fb,2);
s.put(8,1,s.reg(4,1));
s.retire();
}
// guest 0x7583fd
{
Step s(m,0x7583fd,3);
s.set_flag(512,carry(s.reg(8,1),0x5fu,8));
s.set_flag(516,((s.reg(8,1)^0x5fu^(s.reg(8,1)+0x5fu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,1),0x5fu,8));
s.put(8,1,add(s.reg(8,1),0x5fu,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758400
{
Step s(m,0x758400,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x3eu,8));
s.set_flag(516,((t0^0x3eu^(t0-0x3eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x3eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x758403
{
Step s(m,0x758403,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75855b;
}
// guest 0x758409
{
Step s(m,0x758409,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75840b
{
Step s(m,0x75840b,4);
s.put(4,2,zext(s.reg(4,1),8,16));
s.retire();
}
// guest 0x75840f
{
Step s(m,0x75840f,5);
s.set_flag(512,less(s.reg(4,2),0x140u,16));
s.set_flag(516,((s.reg(4,2)^0x140u^(s.reg(4,2)-0x140u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),0x140u,16));
s.put(4,2,sub(s.reg(4,2),0x140u,16));
s.set_flag(519,sless(s.reg(4,2),0x0u,16));
s.set_flag(518,equal(s.reg(4,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758414
{
Step s(m,0x758414,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x758417
{
Step s(m,0x758417,5);
s.retire();
goto L758529;
}
L75841c:
// guest 0x75841c
{
Step s(m,0x75841c,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0x8fu,8));
s.set_flag(516,((t0^0x8fu^(t0-0x8fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x8fu,8));
[[maybe_unused]] const Word t3=sub(t0,0x8fu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75841f
{
Step s(m,0x75841f,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7584af;
}
// guest 0x758425
{
Step s(m,0x758425,3);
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
// guest 0x758428
{
Step s(m,0x758428,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L758551;
}
// guest 0x75842e
{
Step s(m,0x75842e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x758431
{
Step s(m,0x758431,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x758434
{
Step s(m,0x758434,3);
s.put(24,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x758437
{
Step s(m,0x758437,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_xor(s.reg(24,4),0x80u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75843d
{
Step s(m,0x75843d,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75843f
{
Step s(m,0x75843f,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x758441
{
Step s(m,0x758441,7);
[[maybe_unused]] const Word t0=add(0x916bd8u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(20,4,t3);
s.retire();
}
// guest 0x758448
{
Step s(m,0x758448,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75844a
{
Step s(m,0x75844a,2);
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
// guest 0x75844c
{
Step s(m,0x75844c,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L758565;
}
// guest 0x758452
{
Step s(m,0x758452,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x916bdcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x758458
{
Step s(m,0x758458,2);
s.put(8,1,s.reg(4,1));
s.retire();
}
// guest 0x75845a
{
Step s(m,0x75845a,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,1,bit_xor(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75845d
{
Step s(m,0x75845d,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75845f
{
Step s(m,0x75845f,6);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L758565;
}
// guest 0x758465
{
Step s(m,0x758465,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x916bddu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x75846b
{
Step s(m,0x75846b,6);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L758565;
}
// guest 0x758471
{
Step s(m,0x758471,3);
s.put(4,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x758474
{
Step s(m,0x758474,3);
s.put(8,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x758477
{
Step s(m,0x758477,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),0x80u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75847d
{
Step s(m,0x75847d,2);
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
// guest 0x75847f
{
Step s(m,0x75847f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x758481
{
Step s(m,0x758481,5);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(4,2,t2);
s.retire();
}
// guest 0x758486
{
Step s(m,0x758486,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x758489
{
Step s(m,0x758489,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x75848b
{
Step s(m,0x75848b,5);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x758490
{
Step s(m,0x758490,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L758565;
}
// guest 0x758496
{
Step s(m,0x758496,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x758499
{
Step s(m,0x758499,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x3u,32));
s.set_flag(516,((t1^0x3u^(t1-0x3u))>>4)&1);
s.set_flag(523,sborrow(t1,0x3u,32));
[[maybe_unused]] const Word t4=sub(t1,0x3u,32);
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
// guest 0x75849e
{
Step s(m,0x75849e,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x7584a1
{
Step s(m,0x7584a1,5);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1-0x1u))>>4)&1);
s.set_flag(523,sborrow(t1,0x1u,32));
[[maybe_unused]] const Word t4=sub(t1,0x1u,32);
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
// guest 0x7584a6
{
Step s(m,0x7584a6,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7584aa
{
Step s(m,0x7584aa,5);
s.retire();
goto L75853a;
}
L7584af:
// guest 0x7584af
{
Step s(m,0x7584af,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x7584b2
{
Step s(m,0x7584b2,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L758551;
}
// guest 0x7584b8
{
Step s(m,0x7584b8,3);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.set_flag(512,less(t0,0xa1u,8));
s.set_flag(516,((t0^0xa1u^(t0-0xa1u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa1u,8));
[[maybe_unused]] const Word t3=sub(t0,0xa1u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7584bb
{
Step s(m,0x7584bb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x7584be
{
Step s(m,0x7584be,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7584ce;
}
// guest 0x7584c0
{
Step s(m,0x7584c0,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0xc0u,8));
s.set_flag(516,((t0^0xc0u^(t0-0xc0u))>>4)&1);
s.set_flag(523,sborrow(t0,0xc0u,8));
[[maybe_unused]] const Word t3=sub(t0,0xc0u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7584c3
{
Step s(m,0x7584c3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7584ce;
}
// guest 0x7584c5
{
Step s(m,0x7584c5,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x7584c7
{
Step s(m,0x7584c7,5);
[[maybe_unused]] const Word t0=0xff3cu;
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x7584cc
{
Step s(m,0x7584cc,2);
s.retire();
goto L758529;
}
L7584ce:
// guest 0x7584ce
{
Step s(m,0x7584ce,3);
s.put(24,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x7584d1
{
Step s(m,0x7584d1,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_xor(s.reg(24,4),0x80u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7584d7
{
Step s(m,0x7584d7,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7584d9
{
Step s(m,0x7584d9,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7584db
{
Step s(m,0x7584db,7);
[[maybe_unused]] const Word t0=add(0x913390u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(20,4,t3);
s.retire();
}
// guest 0x7584e2
{
Step s(m,0x7584e2,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(24,4)^(s.reg(24,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(24,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7584e4
{
Step s(m,0x7584e4,2);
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
// guest 0x7584e6
{
Step s(m,0x7584e6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75855b;
}
// guest 0x7584e8
{
Step s(m,0x7584e8,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x913394u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x7584ee
{
Step s(m,0x7584ee,2);
s.put(8,1,s.reg(4,1));
s.retire();
}
// guest 0x7584f0
{
Step s(m,0x7584f0,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,1,bit_xor(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7584f3
{
Step s(m,0x7584f3,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(8,1),t0,8));
s.set_flag(516,((s.reg(8,1)^t0^(s.reg(8,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(8,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7584f5
{
Step s(m,0x7584f5,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L75855b;
}
// guest 0x7584f7
{
Step s(m,0x7584f7,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x913395u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,1),t2,8));
s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t2,8));
[[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7584fd
{
Step s(m,0x7584fd,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75855b;
}
// guest 0x7584ff
{
Step s(m,0x7584ff,3);
s.put(8,4,zext(s.reg(4,1),8,32));
s.retire();
}
// guest 0x758502
{
Step s(m,0x758502,3);
s.put(4,4,zext(s.reg(12,1),8,32));
s.retire();
}
// guest 0x758505
{
Step s(m,0x758505,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),0x80u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75850b
{
Step s(m,0x75850b,2);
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
// guest 0x75850d
{
Step s(m,0x75850d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x75850f
{
Step s(m,0x75850f,5);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(8,2,t2);
s.retire();
}
// guest 0x758514
{
Step s(m,0x758514,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x758517
{
Step s(m,0x758517,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x758519
{
Step s(m,0x758519,5);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xfffeu,16));
s.set_flag(516,((t1^0xfffeu^(t1-0xfffeu))>>4)&1);
s.set_flag(523,sborrow(t1,0xfffeu,16));
[[maybe_unused]] const Word t4=sub(t1,0xfffeu,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x75851e
{
Step s(m,0x75851e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75855b;
}
// guest 0x758520
{
Step s(m,0x758520,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x758524
{
Step s(m,0x758524,5);
s.put(20,4,0x1u);
s.retire();
}
L758529:
// guest 0x758529
{
Step s(m,0x758529,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x75852c
{
Step s(m,0x75852c,3);
s.set_flag(512,less(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)-0x2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x2u,32));
s.put(24,4,sub(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L75852f:
// guest 0x75852f
{
Step s(m,0x75852f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x758532
{
Step s(m,0x758532,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
// guest 0x758536
{
Step s(m,0x758536,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L75853a:
// guest 0x75853a
{
Step s(m,0x75853a,2);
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
// guest 0x75853c
{
Step s(m,0x75853c,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L7583c0;
}
L758542:
// guest 0x758542
{
Step s(m,0x758542,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x758543
{
Step s(m,0x758543,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x758544
{
Step s(m,0x758544,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x758545
{
Step s(m,0x758545,2);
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
// guest 0x758547
{
Step s(m,0x758547,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x758548
{
Step s(m,0x758548,1);
return s.ret(0);
}
L758549:
// guest 0x758549
{
Step s(m,0x758549,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75854a
{
Step s(m,0x75854a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75854b
{
Step s(m,0x75854b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75854c
{
Step s(m,0x75854c,3);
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
// guest 0x75854f
{
Step s(m,0x75854f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x758550
{
Step s(m,0x758550,1);
return s.ret(0);
}
L758551:
// guest 0x758551
{
Step s(m,0x758551,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x758552
{
Step s(m,0x758552,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x758553
{
Step s(m,0x758553,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x758554
{
Step s(m,0x758554,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x758559
{
Step s(m,0x758559,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75855a
{
Step s(m,0x75855a,1);
return s.ret(0);
}
L75855b:
// guest 0x75855b
{
Step s(m,0x75855b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75855c
{
Step s(m,0x75855c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75855d
{
Step s(m,0x75855d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75855e
{
Step s(m,0x75855e,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x758563
{
Step s(m,0x758563,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x758564
{
Step s(m,0x758564,1);
return s.ret(0);
}
L758565:
// guest 0x758565
{
Step s(m,0x758565,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x758566
{
Step s(m,0x758566,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x758567
{
Step s(m,0x758567,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x758568
{
Step s(m,0x758568,5);
s.put(0,4,0x3u);
s.retire();
}
// guest 0x75856d
{
Step s(m,0x75856d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75856e
{
Step s(m,0x75856e,1);
return s.ret(0);
}
}
Transfer fn_759340(Machine& m,u32 pc){
switch(pc){
case 0x759340:goto L759340;
case 0x759392:goto L759392;
case 0x7593b4:goto L7593b4;
case 0x7593c0:goto L7593c0;
case 0x7593e4:goto L7593e4;
case 0x7593fd:goto L7593fd;
default: throw Fault{Stop::unknown_pc,pc};
}
L759340:
// guest 0x759340
{
Step s(m,0x759340,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759346
{
Step s(m,0x759346,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x75934b
{
Step s(m,0x75934b,2);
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
// guest 0x75934d
{
Step s(m,0x75934d,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x759354
{
Step s(m,0x759354,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759355
{
Step s(m,0x759355,6);
s.put(24,4,s.load(0xa359b8u,4));
s.retire();
}
// guest 0x75935b
{
Step s(m,0x75935b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75935d
{
Step s(m,0x75935d,3);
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
// guest 0x759360
{
Step s(m,0x759360,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7593d3;
}
L759362:
// guest 0x759362
{
Step s(m,0x759362,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x759368
{
Step s(m,0x759368,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x75936f
{
Step s(m,0x75936f,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x759374
{
Step s(m,0x759374,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759379
{
Step s(m,0x759379,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75937d
{
Step s(m,0x75937d,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x759381
{
Step s(m,0x759381,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759383
{
Step s(m,0x759383,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759384
{
Step s(m,0x759384,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x759389
{
Step s(m,0x759389,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75938d
{
Step s(m,0x75938d,5);
return s.call(0x759340,0x695020,0x759392);
}
L759392:
// guest 0x759392
{
Step s(m,0x759392,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x759394
{
Step s(m,0x759394,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x759398
{
Step s(m,0x759398,3);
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
// guest 0x75939b
{
Step s(m,0x75939b,2);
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
// guest 0x75939d
{
Step s(m,0x75939d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L7593a0:
// guest 0x7593a0
{
Step s(m,0x7593a0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7593a2
{
Step s(m,0x7593a2,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x7593a5
{
Step s(m,0x7593a5,3);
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
// guest 0x7593a8
{
Step s(m,0x7593a8,2);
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
// guest 0x7593aa
{
Step s(m,0x7593aa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7593a0;
}
// guest 0x7593ac
{
Step s(m,0x7593ac,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7593ae
{
Step s(m,0x7593ae,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7593af
{
Step s(m,0x7593af,5);
return s.call(0x759340,0x72e920,0x7593b4);
}
L7593b4:
// guest 0x7593b4
{
Step s(m,0x7593b4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7593b5
{
Step s(m,0x7593b5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7593b9
{
Step s(m,0x7593b9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7593ba
{
Step s(m,0x7593ba,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7593bb
{
Step s(m,0x7593bb,5);
return s.call(0x759340,0x6e9fa0,0x7593c0);
}
L7593c0:
// guest 0x7593c0
{
Step s(m,0x7593c0,3);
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
// guest 0x7593c3
{
Step s(m,0x7593c3,3);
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
// guest 0x7593c6
{
Step s(m,0x7593c6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7593eb;
}
// guest 0x7593c8
{
Step s(m,0x7593c8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7593cb
{
Step s(m,0x7593cb,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7593ce
{
Step s(m,0x7593ce,3);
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
// guest 0x7593d1
{
Step s(m,0x7593d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759362;
}
L7593d3:
// guest 0x7593d3
{
Step s(m,0x7593d3,2);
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
// guest 0x7593d5
{
Step s(m,0x7593d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7593d6
{
Step s(m,0x7593d6,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7593dd
{
Step s(m,0x7593dd,2);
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
// guest 0x7593df
{
Step s(m,0x7593df,5);
return s.call(0x759340,0x694b8e,0x7593e4);
}
L7593e4:
// guest 0x7593e4
{
Step s(m,0x7593e4,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7593ea
{
Step s(m,0x7593ea,1);
return s.ret(0);
}
L7593eb:
// guest 0x7593eb
{
Step s(m,0x7593eb,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7593f2
{
Step s(m,0x7593f2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7593f3
{
Step s(m,0x7593f3,2);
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
// guest 0x7593f5
{
Step s(m,0x7593f5,3);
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
// guest 0x7593f8
{
Step s(m,0x7593f8,5);
return s.call(0x759340,0x694b8e,0x7593fd);
}
L7593fd:
// guest 0x7593fd
{
Step s(m,0x7593fd,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759403
{
Step s(m,0x759403,1);
return s.ret(0);
}
}
Transfer fn_759880(Machine& m,u32 pc){
switch(pc){
case 0x759880:goto L759880;
default: throw Fault{Stop::unknown_pc,pc};
}
L759880:
// guest 0x759880
{
Step s(m,0x759880,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x759884
{
Step s(m,0x759884,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759885
{
Step s(m,0x759885,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759886
{
Step s(m,0x759886,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x75988a
{
Step s(m,0x75988a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75988b
{
Step s(m,0x75988b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75988c
{
Step s(m,0x75988c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x75988e
{
Step s(m,0x75988e,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x759893
{
Step s(m,0x759893,5);
s.put(24,4,0x2u);
s.retire();
}
// guest 0x759898
{
Step s(m,0x759898,2);
s.put(12,1,0x40u);
s.retire();
}
// guest 0x75989a
{
Step s(m,0x75989a,2);
s.retire();
goto L7598a4;
}
L7598a0:
// guest 0x7598a0
{
Step s(m,0x7598a0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
L7598a4:
// guest 0x7598a4
{
Step s(m,0x7598a4,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x7598a6
{
Step s(m,0x7598a6,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598ed;
}
// guest 0x7598a8
{
Step s(m,0x7598a8,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x7598ab
{
Step s(m,0x7598ab,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(0,1,t2);
s.retire();
}
// guest 0x7598ae
{
Step s(m,0x7598ae,2);
s.set_flag(512,less(s.reg(0,1),0x41u,8));
s.set_flag(516,((s.reg(0,1)^0x41u^(s.reg(0,1)-0x41u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x41u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x41u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7598b0
{
Step s(m,0x7598b0,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7598b6;
}
// guest 0x7598b2
{
Step s(m,0x7598b2,2);
s.set_flag(512,less(s.reg(0,1),0x5au,8));
s.set_flag(516,((s.reg(0,1)^0x5au^(s.reg(0,1)-0x5au))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x5au,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x5au,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7598b4
{
Step s(m,0x7598b4,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598f7;
}
L7598b6:
// guest 0x7598b6
{
Step s(m,0x7598b6,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(0,1),t0,8));
s.set_flag(516,((s.reg(0,1)^t0^(s.reg(0,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(0,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7598b8
{
Step s(m,0x7598b8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7598f7;
}
// guest 0x7598ba
{
Step s(m,0x7598ba,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7598be
{
Step s(m,0x7598be,4);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(20,4),1);
[[maybe_unused]] const Word t3=bit_and(t2,0x4u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7598c2
{
Step s(m,0x7598c2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7598d8;
}
// guest 0x7598c4
{
Step s(m,0x7598c4,2);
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
// guest 0x7598c6
{
Step s(m,0x7598c6,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598d8;
}
// guest 0x7598c8
{
Step s(m,0x7598c8,2);
s.set_flag(512,less(s.reg(0,1),0x26u,8));
s.set_flag(516,((s.reg(0,1)^0x26u^(s.reg(0,1)-0x26u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x26u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x26u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7598ca
{
Step s(m,0x7598ca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598d8;
}
// guest 0x7598cc
{
Step s(m,0x7598cc,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(t4,s.reg(12,1),8));
s.set_flag(516,((t4^s.reg(12,1)^(t4-s.reg(12,1)))>>4)&1);
s.set_flag(523,sborrow(t4,s.reg(12,1),8));
[[maybe_unused]] const Word t7=sub(t4,s.reg(12,1),8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x7598d0
{
Step s(m,0x7598d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598d8;
}
// guest 0x7598d2
{
Step s(m,0x7598d2,3);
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
// guest 0x7598d5
{
Step s(m,0x7598d5,3);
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
L7598d8:
// guest 0x7598d8
{
Step s(m,0x7598d8,3);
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
// guest 0x7598db
{
Step s(m,0x7598db,3);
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
// guest 0x7598de
{
Step s(m,0x7598de,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x10u,32));
s.set_flag(516,((t0^0x10u^(t0-0x10u))>>4)&1);
s.set_flag(523,sborrow(t0,0x10u,32));
[[maybe_unused]] const Word t3=sub(t0,0x10u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7598e1
{
Step s(m,0x7598e1,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7598a0;
}
// guest 0x7598e3
{
Step s(m,0x7598e3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7598e4
{
Step s(m,0x7598e4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7598e5
{
Step s(m,0x7598e5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7598e6
{
Step s(m,0x7598e6,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7598eb
{
Step s(m,0x7598eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7598ec
{
Step s(m,0x7598ec,1);
return s.ret(0);
}
L7598ed:
// guest 0x7598ed
{
Step s(m,0x7598ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7598ee
{
Step s(m,0x7598ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7598ef
{
Step s(m,0x7598ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7598f0
{
Step s(m,0x7598f0,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x7598f5
{
Step s(m,0x7598f5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7598f6
{
Step s(m,0x7598f6,1);
return s.ret(0);
}
L7598f7:
// guest 0x7598f7
{
Step s(m,0x7598f7,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x10u,32));
s.set_flag(516,((t0^0x10u^(t0-0x10u))>>4)&1);
s.set_flag(523,sborrow(t0,0x10u,32));
[[maybe_unused]] const Word t3=sub(t0,0x10u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7598fa
{
Step s(m,0x7598fa,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x7598fd
{
Step s(m,0x7598fd,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L759909;
}
// guest 0x7598ff
{
Step s(m,0x7598ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x759900
{
Step s(m,0x759900,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x759901
{
Step s(m,0x759901,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x759902
{
Step s(m,0x759902,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x759907
{
Step s(m,0x759907,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x759908
{
Step s(m,0x759908,1);
return s.ret(0);
}
L759909:
// guest 0x759909
{
Step s(m,0x759909,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x75990b
{
Step s(m,0x75990b,3);
s.set_flag(512,less(s.reg(4,4),0x3u,32));
s.set_flag(516,((s.reg(4,4)^0x3u^(s.reg(4,4)-0x3u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x3u,32));
s.put(4,4,sub(s.reg(4,4),0x3u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75990e
{
Step s(m,0x75990e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759979;
}
// guest 0x759910
{
Step s(m,0x759910,3);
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
// guest 0x759913
{
Step s(m,0x759913,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75994e;
}
// guest 0x759915
{
Step s(m,0x759915,3);
s.set_flag(512,less(s.reg(4,4),0x2u,32));
s.set_flag(516,((s.reg(4,4)^0x2u^(s.reg(4,4)-0x2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x2u,32));
s.put(4,4,sub(s.reg(4,4),0x2u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759918
{
Step s(m,0x759918,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759921;
}
L75991a:
// guest 0x75991a
{
Step s(m,0x75991a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75991b
{
Step s(m,0x75991b,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x75991d
{
Step s(m,0x75991d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75991e
{
Step s(m,0x75991e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75991f
{
Step s(m,0x75991f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x759920
{
Step s(m,0x759920,1);
return s.ret(0);
}
L759921:
// guest 0x759921
{
Step s(m,0x759921,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x759925
{
Step s(m,0x759925,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(4,4),1);
[[maybe_unused]] const Word t3=bit_and(t2,0x4u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759928
{
Step s(m,0x759928,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759944;
}
// guest 0x75992a
{
Step s(m,0x75992a,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x75992c
{
Step s(m,0x75992c,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x3u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x1bu,8));
s.set_flag(516,((t2^0x1bu^(t2-0x1bu))>>4)&1);
s.set_flag(523,sborrow(t2,0x1bu,8));
[[maybe_unused]] const Word t5=sub(t2,0x1bu,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x759930
{
Step s(m,0x759930,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759944;
}
// guest 0x759932
{
Step s(m,0x759932,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x24u,8));
s.set_flag(516,((t2^0x24u^(t2-0x24u))>>4)&1);
s.set_flag(523,sborrow(t2,0x24u,8));
[[maybe_unused]] const Word t5=sub(t2,0x24u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x759936
{
Step s(m,0x759936,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759944;
}
// guest 0x759938
{
Step s(m,0x759938,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x5u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x42u,8));
s.set_flag(516,((t2^0x42u^(t2-0x42u))>>4)&1);
s.set_flag(523,sborrow(t2,0x42u,8));
[[maybe_unused]] const Word t5=sub(t2,0x42u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x75993c
{
Step s(m,0x75993c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759944;
}
// guest 0x75993e
{
Step s(m,0x75993e,2);
s.put(12,1,0xc2u);
s.retire();
}
// guest 0x759940
{
Step s(m,0x759940,2);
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
// guest 0x759942
{
Step s(m,0x759942,2);
s.retire();
goto L7599b4;
}
L759944:
// guest 0x759944
{
Step s(m,0x759944,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x759945
{
Step s(m,0x759945,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x759946
{
Step s(m,0x759946,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x759947
{
Step s(m,0x759947,5);
s.put(0,4,0x6u);
s.retire();
}
// guest 0x75994c
{
Step s(m,0x75994c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75994d
{
Step s(m,0x75994d,1);
return s.ret(0);
}
L75994e:
// guest 0x75994e
{
Step s(m,0x75994e,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x759950
{
Step s(m,0x759950,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x24u,8));
s.set_flag(516,((t2^0x24u^(t2-0x24u))>>4)&1);
s.set_flag(523,sborrow(t2,0x24u,8));
[[maybe_unused]] const Word t5=sub(t2,0x24u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x759954
{
Step s(m,0x759954,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759960;
}
L759956:
// guest 0x759956
{
Step s(m,0x759956,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x759957
{
Step s(m,0x759957,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x759958
{
Step s(m,0x759958,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x759959
{
Step s(m,0x759959,5);
s.put(0,4,0x4u);
s.retire();
}
// guest 0x75995e
{
Step s(m,0x75995e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x75995f
{
Step s(m,0x75995f,1);
return s.ret(0);
}
L759960:
// guest 0x759960
{
Step s(m,0x759960,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x3u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x759963
{
Step s(m,0x759963,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x759966
{
Step s(m,0x759966,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,1,bit_or(s.reg(12,1),0x80u,8));
s.set_flag(519,sless(s.reg(12,1),0x0u,8));
s.set_flag(518,equal(s.reg(12,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759969
{
Step s(m,0x759969,2);
s.set_flag(512,less(s.reg(0,1),0x28u,8));
s.set_flag(516,((s.reg(0,1)^0x28u^(s.reg(0,1)-0x28u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x28u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x28u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75996b
{
Step s(m,0x75996b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759971;
}
// guest 0x75996d
{
Step s(m,0x75996d,2);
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
// guest 0x75996f
{
Step s(m,0x75996f,2);
s.retire();
goto L7599af;
}
L759971:
// guest 0x759971
{
Step s(m,0x759971,2);
s.set_flag(512,less(s.reg(0,1),0x29u,8));
s.set_flag(516,((s.reg(0,1)^0x29u^(s.reg(0,1)-0x29u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x29u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x29u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759973
{
Step s(m,0x759973,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759956;
}
// guest 0x759975
{
Step s(m,0x759975,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x759977
{
Step s(m,0x759977,2);
s.retire();
goto L7599af;
}
L759979:
// guest 0x759979
{
Step s(m,0x759979,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x75997b
{
Step s(m,0x75997b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x75997e
{
Step s(m,0x75997e,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x24u,8));
s.set_flag(516,((t0^0x24u^(t0-0x24u))>>4)&1);
s.set_flag(523,sborrow(t0,0x24u,8));
[[maybe_unused]] const Word t3=sub(t0,0x24u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x759981
{
Step s(m,0x759981,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(12,1,t1);
s.retire();
}
// guest 0x759984
{
Step s(m,0x759984,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75998d;
}
// guest 0x759986
{
Step s(m,0x759986,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,1,bit_or(s.reg(12,1),0x80u,8));
s.set_flag(519,sless(s.reg(12,1),0x0u,8));
s.set_flag(518,equal(s.reg(12,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759989
{
Step s(m,0x759989,2);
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
// guest 0x75998b
{
Step s(m,0x75998b,2);
s.retire();
goto L7599af;
}
L75998d:
// guest 0x75998d
{
Step s(m,0x75998d,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x28u,8));
s.set_flag(516,((t0^0x28u^(t0-0x28u))>>4)&1);
s.set_flag(523,sborrow(t0,0x28u,8));
[[maybe_unused]] const Word t3=sub(t0,0x28u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x759990
{
Step s(m,0x759990,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759996;
}
// guest 0x759992
{
Step s(m,0x759992,2);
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
// guest 0x759994
{
Step s(m,0x759994,2);
s.retire();
goto L7599af;
}
L759996:
// guest 0x759996
{
Step s(m,0x759996,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x29u,8));
s.set_flag(516,((t0^0x29u^(t0-0x29u))>>4)&1);
s.set_flag(523,sborrow(t0,0x29u,8));
[[maybe_unused]] const Word t3=sub(t0,0x29u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x759999
{
Step s(m,0x759999,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75999f;
}
// guest 0x75999b
{
Step s(m,0x75999b,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x75999d
{
Step s(m,0x75999d,2);
s.retire();
goto L7599af;
}
L75999f:
// guest 0x75999f
{
Step s(m,0x75999f,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7599a3
{
Step s(m,0x7599a3,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(8,4),1);
[[maybe_unused]] const Word t3=bit_and(t2,0x2u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7599a6
{
Step s(m,0x7599a6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7599fd;
}
// guest 0x7599a8
{
Step s(m,0x7599a8,3);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.set_flag(512,less(t0,0x2eu,8));
s.set_flag(516,((t0^0x2eu^(t0-0x2eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x2eu,8));
[[maybe_unused]] const Word t3=sub(t0,0x2eu,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7599ab
{
Step s(m,0x7599ab,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7599fd;
}
// guest 0x7599ad
{
Step s(m,0x7599ad,2);
s.put(0,1,0x2u);
s.retire();
}
L7599af:
// guest 0x7599af
{
Step s(m,0x7599af,3);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(t0,0x42u,8));
s.set_flag(516,((t0^0x42u^(t0-0x42u))>>4)&1);
s.set_flag(523,sborrow(t0,0x42u,8));
[[maybe_unused]] const Word t3=sub(t0,0x42u,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7599b2
{
Step s(m,0x7599b2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7599e3;
}
L7599b4:
// guest 0x7599b4
{
Step s(m,0x7599b4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7599b8
{
Step s(m,0x7599b8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7599bb
{
Step s(m,0x7599bb,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7599bd
{
Step s(m,0x7599bd,2);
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
// guest 0x7599bf
{
Step s(m,0x7599bf,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75991a;
}
L7599c5:
// guest 0x7599c5
{
Step s(m,0x7599c5,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.set_flag(512,less(s.reg(4,1),t0,8));
s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t0,8));
[[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
s.set_flag(519,sless(t3,0x0u,8));
s.set_flag(518,equal(t3,0x0u,8));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,8);
[[maybe_unused]] const Word t7=popcount(t6,8);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7599c7
{
Step s(m,0x7599c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7599da;
}
// guest 0x7599c9
{
Step s(m,0x7599c9,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x7599cc
{
Step s(m,0x7599cc,3);
s.set_flag(512,carry(s.reg(8,4),0x10u,32));
s.set_flag(516,((s.reg(8,4)^0x10u^(s.reg(8,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x10u,32));
s.put(8,4,add(s.reg(8,4),0x10u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7599cf
{
Step s(m,0x7599cf,2);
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
// guest 0x7599d1
{
Step s(m,0x7599d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7599c5;
}
// guest 0x7599d3
{
Step s(m,0x7599d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7599d4
{
Step s(m,0x7599d4,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7599d6
{
Step s(m,0x7599d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7599d7
{
Step s(m,0x7599d7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7599d8
{
Step s(m,0x7599d8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7599d9
{
Step s(m,0x7599d9,1);
return s.ret(0);
}
L7599da:
// guest 0x7599da
{
Step s(m,0x7599da,3);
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
// guest 0x7599dd
{
Step s(m,0x7599dd,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75991a;
}
L7599e3:
// guest 0x7599e3
{
Step s(m,0x7599e3,3);
s.put(8,4,zext(s.reg(0,1),8,32));
s.retire();
}
// guest 0x7599e6
{
Step s(m,0x7599e6,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7599ea
{
Step s(m,0x7599ea,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(12,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x7599ed
{
Step s(m,0x7599ed,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7599f1
{
Step s(m,0x7599f1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,less(t0,s.reg(24,4),32));
s.set_flag(516,((t0^s.reg(24,4)^(t0-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(t0,s.reg(24,4),32));
[[maybe_unused]] const Word t3=sub(t0,s.reg(24,4),32);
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
// guest 0x7599f3
{
Step s(m,0x7599f3,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,s.reg(24,4),32));
s.set_flag(516,((t0^s.reg(24,4)^(t0+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(24,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(24,4),32);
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
// guest 0x7599f6
{
Step s(m,0x7599f6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7599f7
{
Step s(m,0x7599f7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7599f8
{
Step s(m,0x7599f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7599f9
{
Step s(m,0x7599f9,2);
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
// guest 0x7599fb
{
Step s(m,0x7599fb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7599fc
{
Step s(m,0x7599fc,1);
return s.ret(0);
}
L7599fd:
// guest 0x7599fd
{
Step s(m,0x7599fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7599fe
{
Step s(m,0x7599fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7599ff
{
Step s(m,0x7599ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x759a00
{
Step s(m,0x759a00,5);
s.put(0,4,0x3u);
s.retire();
}
// guest 0x759a05
{
Step s(m,0x759a05,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x759a06
{
Step s(m,0x759a06,1);
return s.ret(0);
}
}
Transfer fn_759a10(Machine& m,u32 pc){
switch(pc){
case 0x759a10:goto L759a10;
default: throw Fault{Stop::unknown_pc,pc};
}
L759a10:
// guest 0x759a10
{
Step s(m,0x759a10,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x759a13
{
Step s(m,0x759a13,2);
s.set_flag(512,less(s.reg(0,1),0x41u,8));
s.set_flag(516,((s.reg(0,1)^0x41u^(s.reg(0,1)-0x41u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x41u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x41u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a15
{
Step s(m,0x759a15,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759a39;
}
// guest 0x759a17
{
Step s(m,0x759a17,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x759a19
{
Step s(m,0x759a19,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x759a1c
{
Step s(m,0x759a1c,2);
s.set_flag(512,less(s.reg(0,1),0x80u,8));
s.set_flag(516,((s.reg(0,1)^0x80u^(s.reg(0,1)-0x80u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x80u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x80u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a1e
{
Step s(m,0x759a1e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759a33;
}
// guest 0x759a20
{
Step s(m,0x759a20,4);
s.put(8,2,zext(s.reg(0,1),8,16));
s.retire();
}
// guest 0x759a24
{
Step s(m,0x759a24,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x759a26
{
Step s(m,0x759a26,5);
s.set_flag(512,carry(s.reg(8,2),0x80u,16));
s.set_flag(516,((s.reg(8,2)^0x80u^(s.reg(8,2)+0x80u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,2),0x80u,16));
s.put(8,2,add(s.reg(8,2),0x80u,16));
s.set_flag(519,sless(s.reg(8,2),0x0u,16));
s.set_flag(518,equal(s.reg(8,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a2b
{
Step s(m,0x759a2b,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x759a2e
{
Step s(m,0x759a2e,5);
s.retire();
goto L759b04;
}
L759a33:
// guest 0x759a33
{
Step s(m,0x759a33,5);
s.put(0,4,0x3u);
s.retire();
}
// guest 0x759a38
{
Step s(m,0x759a38,1);
return s.ret(0);
}
L759a39:
// guest 0x759a39
{
Step s(m,0x759a39,2);
s.set_flag(512,less(s.reg(0,1),0x46u,8));
s.set_flag(516,((s.reg(0,1)^0x46u^(s.reg(0,1)-0x46u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x46u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x46u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a3b
{
Step s(m,0x759a3b,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759aea;
}
// guest 0x759a41
{
Step s(m,0x759a41,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x759a43
{
Step s(m,0x759a43,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x759a46
{
Step s(m,0x759a46,2);
s.put(0,1,s.reg(8,1));
s.retire();
}
// guest 0x759a48
{
Step s(m,0x759a48,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_xor(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759a4a
{
Step s(m,0x759a4a,2);
s.set_flag(512,less(s.reg(0,1),0xa0u,8));
s.set_flag(516,((s.reg(0,1)^0xa0u^(s.reg(0,1)-0xa0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xa0u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xa0u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a4c
{
Step s(m,0x759a4c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759a5c;
}
// guest 0x759a4e
{
Step s(m,0x759a4e,4);
s.put(8,2,zext(s.reg(0,1),8,16));
s.retire();
}
// guest 0x759a52
{
Step s(m,0x759a52,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x759a54
{
Step s(m,0x759a54,3);
[[maybe_unused]] const Word t0=s.reg(8,2);
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x759a57
{
Step s(m,0x759a57,5);
s.retire();
goto L759b04;
}
L759a5c:
// guest 0x759a5c
{
Step s(m,0x759a5c,2);
s.set_flag(512,less(s.reg(0,1),0xc0u,8));
s.set_flag(516,((s.reg(0,1)^0xc0u^(s.reg(0,1)-0xc0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xc0u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xc0u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a5e
{
Step s(m,0x759a5e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759a8b;
}
// guest 0x759a60
{
Step s(m,0x759a60,3);
s.put(4,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x759a63
{
Step s(m,0x759a63,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x759a64
{
Step s(m,0x759a64,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),0x80u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759a6a
{
Step s(m,0x759a6a,6);
s.set_flag(512,less(s.reg(4,4),0xa0u,32));
s.set_flag(516,((s.reg(4,4)^0xa0u^(s.reg(4,4)-0xa0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0xa0u,32));
s.put(4,4,sub(s.reg(4,4),0xa0u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a70
{
Step s(m,0x759a70,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x759a75
{
Step s(m,0x759a75,2);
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
// guest 0x759a77
{
Step s(m,0x759a77,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(20,4),0x288f3bc9u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759a7d
{
Step s(m,0x759a7d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x759a7e
{
Step s(m,0x759a7e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759a8b;
}
// guest 0x759a80
{
Step s(m,0x759a80,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x759a82
{
Step s(m,0x759a82,4);
s.put(4,2,zext(s.reg(0,1),8,16));
s.retire();
}
// guest 0x759a86
{
Step s(m,0x759a86,3);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x759a89
{
Step s(m,0x759a89,2);
s.retire();
goto L759b04;
}
L759a8b:
// guest 0x759a8b
{
Step s(m,0x759a8b,2);
s.set_flag(512,less(s.reg(0,1),0xb4u,8));
s.set_flag(516,((s.reg(0,1)^0xb4u^(s.reg(0,1)-0xb4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xb4u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xb4u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a8d
{
Step s(m,0x759a8d,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L759abf;
}
// guest 0x759a8f
{
Step s(m,0x759a8f,2);
s.set_flag(512,less(s.reg(0,1),0xfeu,8));
s.set_flag(516,((s.reg(0,1)^0xfeu^(s.reg(0,1)-0xfeu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xfeu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xfeu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a91
{
Step s(m,0x759a91,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L759abf;
}
// guest 0x759a93
{
Step s(m,0x759a93,2);
s.set_flag(512,less(s.reg(0,1),0xd4u,8));
s.set_flag(516,((s.reg(0,1)^0xd4u^(s.reg(0,1)-0xd4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xd4u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xd4u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759a95
{
Step s(m,0x759a95,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759ab5;
}
// guest 0x759a97
{
Step s(m,0x759a97,3);
s.put(4,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x759a9a
{
Step s(m,0x759a9a,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),0x80u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759aa0
{
Step s(m,0x759aa0,6);
s.set_flag(512,less(s.reg(4,4),0xb4u,32));
s.set_flag(516,((s.reg(4,4)^0xb4u^(s.reg(4,4)-0xb4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0xb4u,32));
s.put(4,4,sub(s.reg(4,4),0xb4u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759aa6
{
Step s(m,0x759aa6,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x759aab
{
Step s(m,0x759aab,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.put(8,4,shl(s.reg(8,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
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
// guest 0x759aad
{
Step s(m,0x759aad,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),0xbffffd77u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x759ab3
{
Step s(m,0x759ab3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L759abf;
}
L759ab5:
// guest 0x759ab5
{
Step s(m,0x759ab5,4);
s.put(0,2,zext(s.reg(0,1),8,16));
s.retire();
}
// guest 0x759ab9
{
Step s(m,0x759ab9,4);
s.set_flag(512,carry(s.reg(0,2),0x2d0u,16));
s.set_flag(516,((s.reg(0,2)^0x2d0u^(s.reg(0,2)+0x2d0u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,2),0x2d0u,16));
s.put(0,2,add(s.reg(0,2),0x2d0u,16));
s.set_flag(519,sless(s.reg(0,2),0x0u,16));
s.set_flag(518,equal(s.reg(0,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759abd
{
Step s(m,0x759abd,2);
s.retire();
goto L759aff;
}
L759abf:
// guest 0x759abf
{
Step s(m,0x759abf,2);
s.set_flag(512,less(s.reg(0,1),0xa1u,8));
s.set_flag(516,((s.reg(0,1)^0xa1u^(s.reg(0,1)-0xa1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xa1u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xa1u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759ac1
{
Step s(m,0x759ac1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759acc;
}
// guest 0x759ac3
{
Step s(m,0x759ac3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x759ac5
{
Step s(m,0x759ac5,5);
[[maybe_unused]] const Word t0=0x2018u;
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x759aca
{
Step s(m,0x759aca,2);
s.retire();
goto L759b04;
}
L759acc:
// guest 0x759acc
{
Step s(m,0x759acc,2);
s.set_flag(512,less(s.reg(0,1),0xa2u,8));
s.set_flag(516,((s.reg(0,1)^0xa2u^(s.reg(0,1)-0xa2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xa2u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xa2u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759ace
{
Step s(m,0x759ace,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759ad9;
}
// guest 0x759ad0
{
Step s(m,0x759ad0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x759ad2
{
Step s(m,0x759ad2,5);
[[maybe_unused]] const Word t0=0x2019u;
s.store(s.reg(0,4),2,t0);
s.retire();
}
// guest 0x759ad7
{
Step s(m,0x759ad7,2);
s.retire();
goto L759b04;
}
L759ad9:
// guest 0x759ad9
{
Step s(m,0x759ad9,2);
s.set_flag(512,less(s.reg(0,1),0xafu,8));
s.set_flag(516,((s.reg(0,1)^0xafu^(s.reg(0,1)-0xafu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0xafu,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0xafu,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759adb
{
Step s(m,0x759adb,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759a33;
}
// guest 0x759ae1
{
Step s(m,0x759ae1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x759ae3
{
Step s(m,0x759ae3,5);
[[maybe_unused]] const Word t0=0x2015u;
s.store(s.reg(4,4),2,t0);
s.retire();
}
// guest 0x759ae8
{
Step s(m,0x759ae8,2);
s.retire();
goto L759b04;
}
L759aea:
// guest 0x759aea
{
Step s(m,0x759aea,2);
s.set_flag(512,less(s.reg(0,1),0x42u,8));
s.set_flag(516,((s.reg(0,1)^0x42u^(s.reg(0,1)-0x42u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),0x42u,8));
[[maybe_unused]] const Word t2=sub(s.reg(0,1),0x42u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x759aec
{
Step s(m,0x759aec,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L759b17;
}
// guest 0x759aee
{
Step s(m,0x759aee,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x759af0
{
Step s(m,0x759af0,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x759af3
{
Step s(m,0x759af3,2);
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
// guest 0x759af5
{
Step s(m,0x759af5,6);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L759a33;
}
// guest 0x759afb
{
Step s(m,0x759afb,4);
s.put(0,2,zext(s.reg(0,1),8,16));
s.retire();
}
L759aff:
// guest 0x759aff
{
Step s(m,0x759aff,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x759b01
{
Step s(m,0x759b01,3);
[[maybe_unused]] const Word t0=s.reg(0,2);
s.store(s.reg(4,4),2,t0);
s.retire();
}
L759b04:
// guest 0x759b04
{
Step s(m,0x759b04,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0+0x3u))>>4)&1);
s.set_flag(523,scarry(t0,0x3u,32));
[[maybe_unused]] const Word t3=add(t0,0x3u,32);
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
// guest 0x759b07
{
Step s(m,0x759b07,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x759b0b
{
Step s(m,0x759b0b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0xfffffffdu,32));
s.set_flag(516,((t0^0xfffffffdu^(t0+0xfffffffdu))>>4)&1);
s.set_flag(523,scarry(t0,0xfffffffdu,32));
[[maybe_unused]] const Word t3=add(t0,0xfffffffdu,32);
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
// guest 0x759b0e
{
Step s(m,0x759b0e,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0+0x2u))>>4)&1);
s.set_flag(523,scarry(t0,0x2u,32));
[[maybe_unused]] const Word t3=add(t0,0x2u,32);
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
// guest 0x759b11
{
Step s(m,0x759b11,3);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
s.set_flag(512,carry(t0,0xffffffffu,32));
s.set_flag(516,((t0^0xffffffffu^(t0+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(t0,0xffffffffu,32));
[[maybe_unused]] const Word t3=add(t0,0xffffffffu,32);
s.store(s.reg(12,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(12,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x759b14
{
Step s(m,0x759b14,2);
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
// guest 0x759b16
{
Step s(m,0x759b16,1);
return s.ret(0);
}
L759b17:
// guest 0x759b17
{
Step s(m,0x759b17,5);
s.put(0,4,0xfffffffdu);
s.retire();
}
// guest 0x759b1c
{
Step s(m,0x759b1c,1);
return s.ret(0);
}
}
Transfer fn_75aba0(Machine& m,u32 pc){
switch(pc){
case 0x75aba0:goto L75aba0;
default: throw Fault{Stop::unknown_pc,pc};
}
L75aba0:
// guest 0x75aba0
{
Step s(m,0x75aba0,4);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,2,bit_or(s.reg(0,2),0xffffu,16));
s.set_flag(519,sless(s.reg(0,2),0x0u,16));
s.set_flag(518,equal(s.reg(0,2),0x0u,16));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,2),0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75aba4
{
Step s(m,0x75aba4,1);
return s.ret(0);
}
}
Transfer fn_75ad20(Machine& m,u32 pc){
switch(pc){
case 0x75ad20:goto L75ad20;
case 0x75ad72:goto L75ad72;
case 0x75ad94:goto L75ad94;
case 0x75ada0:goto L75ada0;
case 0x75adc4:goto L75adc4;
case 0x75addd:goto L75addd;
default: throw Fault{Stop::unknown_pc,pc};
}
L75ad20:
// guest 0x75ad20
{
Step s(m,0x75ad20,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75ad26
{
Step s(m,0x75ad26,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x75ad2b
{
Step s(m,0x75ad2b,2);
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
// guest 0x75ad2d
{
Step s(m,0x75ad2d,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75ad34
{
Step s(m,0x75ad34,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad35
{
Step s(m,0x75ad35,6);
s.put(24,4,s.load(0xa359e0u,4));
s.retire();
}
// guest 0x75ad3b
{
Step s(m,0x75ad3b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75ad3d
{
Step s(m,0x75ad3d,3);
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
// guest 0x75ad40
{
Step s(m,0x75ad40,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75adb3;
}
L75ad42:
// guest 0x75ad42
{
Step s(m,0x75ad42,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x75ad48
{
Step s(m,0x75ad48,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x75ad4f
{
Step s(m,0x75ad4f,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x75ad54
{
Step s(m,0x75ad54,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad59
{
Step s(m,0x75ad59,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75ad5d
{
Step s(m,0x75ad5d,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x75ad61
{
Step s(m,0x75ad61,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad63
{
Step s(m,0x75ad63,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad64
{
Step s(m,0x75ad64,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x75ad69
{
Step s(m,0x75ad69,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75ad6d
{
Step s(m,0x75ad6d,5);
return s.call(0x75ad20,0x695020,0x75ad72);
}
L75ad72:
// guest 0x75ad72
{
Step s(m,0x75ad72,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75ad74
{
Step s(m,0x75ad74,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75ad78
{
Step s(m,0x75ad78,3);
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
// guest 0x75ad7b
{
Step s(m,0x75ad7b,2);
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
// guest 0x75ad7d
{
Step s(m,0x75ad7d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L75ad80:
// guest 0x75ad80
{
Step s(m,0x75ad80,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x75ad82
{
Step s(m,0x75ad82,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x75ad85
{
Step s(m,0x75ad85,3);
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
// guest 0x75ad88
{
Step s(m,0x75ad88,2);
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
// guest 0x75ad8a
{
Step s(m,0x75ad8a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75ad80;
}
// guest 0x75ad8c
{
Step s(m,0x75ad8c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad8e
{
Step s(m,0x75ad8e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad8f
{
Step s(m,0x75ad8f,5);
return s.call(0x75ad20,0x72e920,0x75ad94);
}
L75ad94:
// guest 0x75ad94
{
Step s(m,0x75ad94,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad95
{
Step s(m,0x75ad95,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75ad99
{
Step s(m,0x75ad99,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad9a
{
Step s(m,0x75ad9a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75ad9b
{
Step s(m,0x75ad9b,5);
return s.call(0x75ad20,0x6e9fa0,0x75ada0);
}
L75ada0:
// guest 0x75ada0
{
Step s(m,0x75ada0,3);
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
// guest 0x75ada3
{
Step s(m,0x75ada3,3);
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
// guest 0x75ada6
{
Step s(m,0x75ada6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75adcb;
}
// guest 0x75ada8
{
Step s(m,0x75ada8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75adab
{
Step s(m,0x75adab,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75adae
{
Step s(m,0x75adae,3);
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
// guest 0x75adb1
{
Step s(m,0x75adb1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75ad42;
}
L75adb3:
// guest 0x75adb3
{
Step s(m,0x75adb3,2);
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
// guest 0x75adb5
{
Step s(m,0x75adb5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75adb6
{
Step s(m,0x75adb6,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75adbd
{
Step s(m,0x75adbd,2);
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
// guest 0x75adbf
{
Step s(m,0x75adbf,5);
return s.call(0x75ad20,0x694b8e,0x75adc4);
}
L75adc4:
// guest 0x75adc4
{
Step s(m,0x75adc4,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75adca
{
Step s(m,0x75adca,1);
return s.ret(0);
}
L75adcb:
// guest 0x75adcb
{
Step s(m,0x75adcb,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75add2
{
Step s(m,0x75add2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75add3
{
Step s(m,0x75add3,2);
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
// guest 0x75add5
{
Step s(m,0x75add5,3);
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
// guest 0x75add8
{
Step s(m,0x75add8,5);
return s.call(0x75ad20,0x694b8e,0x75addd);
}
L75addd:
// guest 0x75addd
{
Step s(m,0x75addd,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75ade3
{
Step s(m,0x75ade3,1);
return s.ret(0);
}
}
Transfer fn_75b420(Machine& m,u32 pc){
switch(pc){
case 0x75b420:goto L75b420;
case 0x75b472:goto L75b472;
case 0x75b494:goto L75b494;
case 0x75b4a0:goto L75b4a0;
case 0x75b4c4:goto L75b4c4;
case 0x75b4dd:goto L75b4dd;
default: throw Fault{Stop::unknown_pc,pc};
}
L75b420:
// guest 0x75b420
{
Step s(m,0x75b420,6);
s.set_flag(512,less(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)-0x104u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x104u,32));
s.put(16,4,sub(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75b426
{
Step s(m,0x75b426,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x75b42b
{
Step s(m,0x75b42b,2);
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
// guest 0x75b42d
{
Step s(m,0x75b42d,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75b434
{
Step s(m,0x75b434,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b435
{
Step s(m,0x75b435,6);
s.put(24,4,s.load(0xa35a08u,4));
s.retire();
}
// guest 0x75b43b
{
Step s(m,0x75b43b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75b43d
{
Step s(m,0x75b43d,3);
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
// guest 0x75b440
{
Step s(m,0x75b440,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75b4b3;
}
L75b442:
// guest 0x75b442
{
Step s(m,0x75b442,6);
s.put(4,4,s.load(0x8f52e0u,4));
s.retire();
}
// guest 0x75b448
{
Step s(m,0x75b448,7);
s.put(8,2,s.load(0x8f52e4u,2));
s.retire();
}
// guest 0x75b44f
{
Step s(m,0x75b44f,5);
s.put(0,1,s.load(0x8f52e6u,1));
s.retire();
}
// guest 0x75b454
{
Step s(m,0x75b454,5);
[[maybe_unused]] const Word t0=0xf9u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b459
{
Step s(m,0x75b459,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75b45d
{
Step s(m,0x75b45d,4);
[[maybe_unused]] const Word t0=add(0xfu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x75b461
{
Step s(m,0x75b461,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b463
{
Step s(m,0x75b463,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b464
{
Step s(m,0x75b464,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,2);
s.store(t0,2,t1);
s.retire();
}
// guest 0x75b469
{
Step s(m,0x75b469,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x75b46d
{
Step s(m,0x75b46d,5);
return s.call(0x75b420,0x695020,0x75b472);
}
L75b472:
// guest 0x75b472
{
Step s(m,0x75b472,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75b474
{
Step s(m,0x75b474,4);
[[maybe_unused]] const Word t0=add(0x16u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75b478
{
Step s(m,0x75b478,3);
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
// guest 0x75b47b
{
Step s(m,0x75b47b,2);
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
// guest 0x75b47d
{
Step s(m,0x75b47d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L75b480:
// guest 0x75b480
{
Step s(m,0x75b480,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x75b482
{
Step s(m,0x75b482,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(4,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x75b485
{
Step s(m,0x75b485,3);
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
// guest 0x75b488
{
Step s(m,0x75b488,2);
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
// guest 0x75b48a
{
Step s(m,0x75b48a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75b480;
}
// guest 0x75b48c
{
Step s(m,0x75b48c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b48e
{
Step s(m,0x75b48e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b48f
{
Step s(m,0x75b48f,5);
return s.call(0x75b420,0x72e920,0x75b494);
}
L75b494:
// guest 0x75b494
{
Step s(m,0x75b494,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b495
{
Step s(m,0x75b495,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75b499
{
Step s(m,0x75b499,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b49a
{
Step s(m,0x75b49a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75b49b
{
Step s(m,0x75b49b,5);
return s.call(0x75b420,0x6e9fa0,0x75b4a0);
}
L75b4a0:
// guest 0x75b4a0
{
Step s(m,0x75b4a0,3);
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
// guest 0x75b4a3
{
Step s(m,0x75b4a3,3);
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
// guest 0x75b4a6
{
Step s(m,0x75b4a6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75b4cb;
}
// guest 0x75b4a8
{
Step s(m,0x75b4a8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75b4ab
{
Step s(m,0x75b4ab,3);
s.set_flag(512,carry(s.reg(24,4),0xcu,32));
s.set_flag(516,((s.reg(24,4)^0xcu^(s.reg(24,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0xcu,32));
s.put(24,4,add(s.reg(24,4),0xcu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75b4ae
{
Step s(m,0x75b4ae,3);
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
// guest 0x75b4b1
{
Step s(m,0x75b4b1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75b442;
}
L75b4b3:
// guest 0x75b4b3
{
Step s(m,0x75b4b3,2);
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
// guest 0x75b4b5
{
Step s(m,0x75b4b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75b4b6
{
Step s(m,0x75b4b6,7);
[[maybe_unused]] const Word t0=add(0x100u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75b4bd
{
Step s(m,0x75b4bd,2);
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
// guest 0x75b4bf
{
Step s(m,0x75b4bf,5);
return s.call(0x75b420,0x694b8e,0x75b4c4);
}
L75b4c4:
// guest 0x75b4c4
{
Step s(m,0x75b4c4,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75b4ca
{
Step s(m,0x75b4ca,1);
return s.ret(0);
}
L75b4cb:
// guest 0x75b4cb
{
Step s(m,0x75b4cb,7);
[[maybe_unused]] const Word t0=add(0x104u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75b4d2
{
Step s(m,0x75b4d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75b4d3
{
Step s(m,0x75b4d3,2);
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
// guest 0x75b4d5
{
Step s(m,0x75b4d5,3);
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
// guest 0x75b4d8
{
Step s(m,0x75b4d8,5);
return s.call(0x75b420,0x694b8e,0x75b4dd);
}
L75b4dd:
// guest 0x75b4dd
{
Step s(m,0x75b4dd,6);
s.set_flag(512,carry(s.reg(16,4),0x104u,32));
s.set_flag(516,((s.reg(16,4)^0x104u^(s.reg(16,4)+0x104u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x104u,32));
s.put(16,4,add(s.reg(16,4),0x104u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75b4e3
{
Step s(m,0x75b4e3,1);
return s.ret(0);
}
}
Transfer fn_75c520(Machine& m,u32 pc){
switch(pc){
case 0x75c520:goto L75c520;
case 0x75c55c:goto L75c55c;
default: throw Fault{Stop::unknown_pc,pc};
}
L75c520:
// guest 0x75c520
{
Step s(m,0x75c520,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c523
{
Step s(m,0x75c523,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c524
{
Step s(m,0x75c524,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x75c527
{
Step s(m,0x75c527,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c528
{
Step s(m,0x75c528,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x18u,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x75c52b
{
Step s(m,0x75c52b,2);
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
// guest 0x75c52d
{
Step s(m,0x75c52d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c530
{
Step s(m,0x75c530,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x75c532
{
Step s(m,0x75c532,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(8,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,0x0u);
s.put(8,4,sar(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x75c534
{
Step s(m,0x75c534,3);
s.set_flag(512,less(s.reg(24,4),0x14u,32));
s.set_flag(516,((s.reg(24,4)^0x14u^(s.reg(24,4)-0x14u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x14u,32));
s.put(24,4,sub(s.reg(24,4),0x14u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75c537
{
Step s(m,0x75c537,2);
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
// guest 0x75c539
{
Step s(m,0x75c539,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75c542;
}
// guest 0x75c53b
{
Step s(m,0x75c53b,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x75c53d
{
Step s(m,0x75c53d,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_or(s.reg(4,4),0x2u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75c540
{
Step s(m,0x75c540,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,0x0u);
s.put(4,4,sar(s.reg(4,4),0x1u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
L75c542:
// guest 0x75c542
{
Step s(m,0x75c542,5);
s.put(8,4,0x7fffffffu);
s.retire();
}
// guest 0x75c547
{
Step s(m,0x75c547,2);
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
// guest 0x75c549
{
Step s(m,0x75c549,2);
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
// guest 0x75c54b
{
Step s(m,0x75c54b,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L75c553;
}
L75c54d:
// guest 0x75c54d
{
Step s(m,0x75c54d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75c54e
{
Step s(m,0x75c54e,3);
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
// guest 0x75c551
{
Step s(m,0x75c551,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75c552
{
Step s(m,0x75c552,1);
return s.ret(0);
}
L75c553:
// guest 0x75c553
{
Step s(m,0x75c553,2);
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
// guest 0x75c555
{
Step s(m,0x75c555,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c556
{
Step s(m,0x75c556,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c557
{
Step s(m,0x75c557,5);
return s.call(0x75c520,0x6ec4f0,0x75c55c);
}
L75c55c:
// guest 0x75c55c
{
Step s(m,0x75c55c,3);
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
// guest 0x75c55f
{
Step s(m,0x75c55f,3);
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
// guest 0x75c562
{
Step s(m,0x75c562,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75c54d;
}
// guest 0x75c564
{
Step s(m,0x75c564,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x75c566
{
Step s(m,0x75c566,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x75c56a
{
Step s(m,0x75c56a,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75c56d
{
Step s(m,0x75c56d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75c570
{
Step s(m,0x75c570,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x75c574
{
Step s(m,0x75c574,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75c575
{
Step s(m,0x75c575,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75c578
{
Step s(m,0x75c578,2);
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
// guest 0x75c57a
{
Step s(m,0x75c57a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75c57b
{
Step s(m,0x75c57b,1);
return s.ret(0);
}
}
Transfer fn_75c580(Machine& m,u32 pc){
switch(pc){
case 0x75c580:goto L75c580;
case 0x75c5ab:goto L75c5ab;
default: throw Fault{Stop::unknown_pc,pc};
}
L75c580:
// guest 0x75c580
{
Step s(m,0x75c580,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c583
{
Step s(m,0x75c583,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c584
{
Step s(m,0x75c584,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x75c587
{
Step s(m,0x75c587,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
s.put(24,4,sub(s.reg(24,4),t1,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x75c58a
{
Step s(m,0x75c58a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c58d
{
Step s(m,0x75c58d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c58e
{
Step s(m,0x75c58e,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x18u,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x75c591
{
Step s(m,0x75c591,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x75c593
{
Step s(m,0x75c593,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(8,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,0x0u);
s.put(8,4,sar(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x75c595
{
Step s(m,0x75c595,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(24,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,0x0u);
s.put(24,4,sar(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x75c597
{
Step s(m,0x75c597,2);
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
// guest 0x75c599
{
Step s(m,0x75c599,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75c5a2;
}
// guest 0x75c59b
{
Step s(m,0x75c59b,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x75c59d
{
Step s(m,0x75c59d,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_or(s.reg(4,4),0x2u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75c5a0
{
Step s(m,0x75c5a0,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,0x0u);
s.put(4,4,sar(s.reg(4,4),0x1u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
L75c5a2:
// guest 0x75c5a2
{
Step s(m,0x75c5a2,2);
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
// guest 0x75c5a4
{
Step s(m,0x75c5a4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c5a5
{
Step s(m,0x75c5a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75c5a6
{
Step s(m,0x75c5a6,5);
return s.call(0x75c580,0x717900,0x75c5ab);
}
L75c5ab:
// guest 0x75c5ab
{
Step s(m,0x75c5ab,3);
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
// guest 0x75c5ae
{
Step s(m,0x75c5ae,3);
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
// guest 0x75c5b1
{
Step s(m,0x75c5b1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75c5b8;
}
// guest 0x75c5b3
{
Step s(m,0x75c5b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75c5b4
{
Step s(m,0x75c5b4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75c5b6
{
Step s(m,0x75c5b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75c5b7
{
Step s(m,0x75c5b7,1);
return s.ret(0);
}
L75c5b8:
// guest 0x75c5b8
{
Step s(m,0x75c5b8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x75c5ba
{
Step s(m,0x75c5ba,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c5bd
{
Step s(m,0x75c5bd,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x75c5c0
{
Step s(m,0x75c5c0,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75c5c3
{
Step s(m,0x75c5c3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75c5c6
{
Step s(m,0x75c5c6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x75c5c9
{
Step s(m,0x75c5c9,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x75c5cc
{
Step s(m,0x75c5cc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75c5cd
{
Step s(m,0x75c5cd,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75c5d0
{
Step s(m,0x75c5d0,2);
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
// guest 0x75c5d2
{
Step s(m,0x75c5d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75c5d3
{
Step s(m,0x75c5d3,1);
return s.ret(0);
}
}
Transfer fn_75d580(Machine& m,u32 pc){
switch(pc){
case 0x75d580:goto L75d580;
case 0x75d5aa:goto L75d5aa;
case 0x75d5c5:goto L75d5c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L75d580:
// guest 0x75d580
{
Step s(m,0x75d580,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x75d582
{
Step s(m,0x75d582,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d583
{
Step s(m,0x75d583,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x75d586
{
Step s(m,0x75d586,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75d589
{
Step s(m,0x75d589,2);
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
// guest 0x75d58b
{
Step s(m,0x75d58b,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x75d58e
{
Step s(m,0x75d58e,3);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(t0,0x8u,32));
s.set_flag(516,((t0^0x8u^(t0-0x8u))>>4)&1);
s.set_flag(523,sborrow(t0,0x8u,32));
[[maybe_unused]] const Word t3=sub(t0,0x8u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75d591
{
Step s(m,0x75d591,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L75d5b4;
}
// guest 0x75d593
{
Step s(m,0x75d593,5);
s.put(8,4,0x7fffffffu);
s.retire();
}
// guest 0x75d598
{
Step s(m,0x75d598,2);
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
// guest 0x75d59a
{
Step s(m,0x75d59a,2);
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
// guest 0x75d59c
{
Step s(m,0x75d59c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L75d5b4;
}
// guest 0x75d59e
{
Step s(m,0x75d59e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d59f
{
Step s(m,0x75d59f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d5a0
{
Step s(m,0x75d5a0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x75d5a4
{
Step s(m,0x75d5a4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d5a5
{
Step s(m,0x75d5a5,5);
return s.call(0x75d580,0x695030,0x75d5aa);
}
L75d5aa:
// guest 0x75d5aa
{
Step s(m,0x75d5aa,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(24,4),32));
s.set_flag(516,((t1^s.reg(24,4)^(t1+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(24,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(24,4),32);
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
// guest 0x75d5ad
{
Step s(m,0x75d5ad,3);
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
// guest 0x75d5b0
{
Step s(m,0x75d5b0,2);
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
// guest 0x75d5b2
{
Step s(m,0x75d5b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75d5b3
{
Step s(m,0x75d5b3,1);
return s.ret(0);
}
L75d5b4:
// guest 0x75d5b4
{
Step s(m,0x75d5b4,6);
s.put(4,4,s.load(0xa17fb0u,4));
s.retire();
}
// guest 0x75d5ba
{
Step s(m,0x75d5ba,5);
[[maybe_unused]] const Word t0=0x97d4e4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d5bf
{
Step s(m,0x75d5bf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d5c0
{
Step s(m,0x75d5c0,5);
return s.call(0x75d580,0x6e0f80,0x75d5c5);
}
L75d5c5:
// guest 0x75d5c5
{
Step s(m,0x75d5c5,3);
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
// guest 0x75d5c8
{
Step s(m,0x75d5c8,3);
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
// guest 0x75d5cb
{
Step s(m,0x75d5cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75d5cc
{
Step s(m,0x75d5cc,1);
return s.ret(0);
}
}
Transfer fn_75d640(Machine& m,u32 pc){
switch(pc){
case 0x75d640:goto L75d640;
case 0x75d66d:goto L75d66d;
case 0x75d689:goto L75d689;
default: throw Fault{Stop::unknown_pc,pc};
}
L75d640:
// guest 0x75d640
{
Step s(m,0x75d640,3);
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
// guest 0x75d643
{
Step s(m,0x75d643,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x75d647
{
Step s(m,0x75d647,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x75d64a
{
Step s(m,0x75d64a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d64b
{
Step s(m,0x75d64b,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75d64f
{
Step s(m,0x75d64f,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x75d653
{
Step s(m,0x75d653,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d654
{
Step s(m,0x75d654,5);
[[maybe_unused]] const Word t0=0xa35d64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d659
{
Step s(m,0x75d659,5);
[[maybe_unused]] const Word t0=0x97d4fcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d65e
{
Step s(m,0x75d65e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d65f
{
Step s(m,0x75d65f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d660
{
Step s(m,0x75d660,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75d668
{
Step s(m,0x75d668,5);
return s.call(0x75d640,0x6e7b90,0x75d66d);
}
L75d66d:
// guest 0x75d66d
{
Step s(m,0x75d66d,3);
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
// guest 0x75d670
{
Step s(m,0x75d670,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75d672
{
Step s(m,0x75d672,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75d678;
}
// guest 0x75d674
{
Step s(m,0x75d674,3);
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
// guest 0x75d677
{
Step s(m,0x75d677,1);
return s.ret(0);
}
L75d678:
// guest 0x75d678
{
Step s(m,0x75d678,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x75d67b
{
Step s(m,0x75d67b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75d67f
{
Step s(m,0x75d67f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75d680
{
Step s(m,0x75d680,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75d684
{
Step s(m,0x75d684,5);
return s.call(0x75d640,0x75d380,0x75d689);
}
L75d689:
// guest 0x75d689
{
Step s(m,0x75d689,3);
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
// guest 0x75d68c
{
Step s(m,0x75d68c,3);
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
// guest 0x75d68f
{
Step s(m,0x75d68f,1);
return s.ret(0);
}
}
Transfer fn_75e6d0(Machine& m,u32 pc){
switch(pc){
case 0x75e6d0:goto L75e6d0;
case 0x75e707:goto L75e707;
case 0x75e727:goto L75e727;
case 0x75e739:goto L75e739;
case 0x75e74e:goto L75e74e;
case 0x75e761:goto L75e761;
case 0x75e76f:goto L75e76f;
default: throw Fault{Stop::unknown_pc,pc};
}
L75e6d0:
// guest 0x75e6d0
{
Step s(m,0x75e6d0,3);
s.set_flag(512,less(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)-0x14u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x14u,32));
s.put(16,4,sub(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75e6d3
{
Step s(m,0x75e6d3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e6d4
{
Step s(m,0x75e6d4,5);
s.put(24,4,0xa35ec8u);
s.retire();
}
// guest 0x75e6d9
{
Step s(m,0x75e6d9,5);
[[maybe_unused]] const Word t0=0xa35dd8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e6de
{
Step s(m,0x75e6de,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75e6e2
{
Step s(m,0x75e6e2,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xa35fb8u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75e6ea
{
Step s(m,0x75e6ea,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xa360f0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75e6f2
{
Step s(m,0x75e6f2,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xa36218u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75e6fa
{
Step s(m,0x75e6fa,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75e702
{
Step s(m,0x75e702,5);
return s.call(0x75e6d0,0x6da5c0,0x75e707);
}
L75e707:
// guest 0x75e707
{
Step s(m,0x75e707,3);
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
// guest 0x75e70a
{
Step s(m,0x75e70a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75e70c
{
Step s(m,0x75e70c,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75e774;
}
// guest 0x75e70e
{
Step s(m,0x75e70e,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e70f
{
Step s(m,0x75e70f,5);
[[maybe_unused]] const Word t0=0x3f5u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e714
{
Step s(m,0x75e714,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e716
{
Step s(m,0x75e716,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e718
{
Step s(m,0x75e718,5);
[[maybe_unused]] const Word t0=0xa362d8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e71d
{
Step s(m,0x75e71d,5);
[[maybe_unused]] const Word t0=0x8dea90u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e722
{
Step s(m,0x75e722,5);
return s.call(0x75e6d0,0x6e9610,0x75e727);
}
L75e727:
// guest 0x75e727
{
Step s(m,0x75e727,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x75e729
{
Step s(m,0x75e729,3);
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
// guest 0x75e72c
{
Step s(m,0x75e72c,2);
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
// guest 0x75e72e
{
Step s(m,0x75e72e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75e773;
}
// guest 0x75e730
{
Step s(m,0x75e730,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e731
{
Step s(m,0x75e731,2);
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
L75e733:
// guest 0x75e733
{
Step s(m,0x75e733,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e734
{
Step s(m,0x75e734,5);
return s.call(0x75e6d0,0x6da5c0,0x75e739);
}
L75e739:
// guest 0x75e739
{
Step s(m,0x75e739,3);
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
// guest 0x75e73c
{
Step s(m,0x75e73c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75e73e
{
Step s(m,0x75e73e,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L75e772;
}
// guest 0x75e740
{
Step s(m,0x75e740,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75e743
{
Step s(m,0x75e743,3);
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
// guest 0x75e746
{
Step s(m,0x75e746,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e747
{
Step s(m,0x75e747,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e748
{
Step s(m,0x75e748,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e749
{
Step s(m,0x75e749,5);
return s.call(0x75e6d0,0x6e9fa0,0x75e74e);
}
L75e74e:
// guest 0x75e74e
{
Step s(m,0x75e74e,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(24,4,t3);
s.retire();
}
// guest 0x75e752
{
Step s(m,0x75e752,3);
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
// guest 0x75e755
{
Step s(m,0x75e755,3);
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
// guest 0x75e758
{
Step s(m,0x75e758,2);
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
// guest 0x75e75a
{
Step s(m,0x75e75a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75e733;
}
// guest 0x75e75c
{
Step s(m,0x75e75c,5);
return s.call(0x75e6d0,0x6e0fc0,0x75e761);
}
L75e761:
// guest 0x75e761
{
Step s(m,0x75e761,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75e763
{
Step s(m,0x75e763,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75e772;
}
// guest 0x75e765
{
Step s(m,0x75e765,5);
[[maybe_unused]] const Word t0=0x97d614u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e76a
{
Step s(m,0x75e76a,5);
return s.call(0x75e6d0,0x6e86f0,0x75e76f);
}
L75e76f:
// guest 0x75e76f
{
Step s(m,0x75e76f,3);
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
L75e772:
// guest 0x75e772
{
Step s(m,0x75e772,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L75e773:
// guest 0x75e773
{
Step s(m,0x75e773,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L75e774:
// guest 0x75e774
{
Step s(m,0x75e774,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75e775
{
Step s(m,0x75e775,3);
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
// guest 0x75e778
{
Step s(m,0x75e778,1);
return s.ret(0);
}
}
Transfer fn_75e780(Machine& m,u32 pc){
switch(pc){
case 0x75e780:goto L75e780;
case 0x75e79a:goto L75e79a;
case 0x75e7b2:goto L75e7b2;
default: throw Fault{Stop::unknown_pc,pc};
}
L75e780:
// guest 0x75e780
{
Step s(m,0x75e780,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75e784
{
Step s(m,0x75e784,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75e786
{
Step s(m,0x75e786,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75e79e;
}
// guest 0x75e788
{
Step s(m,0x75e788,5);
s.put(0,4,s.load(0xa6e5c4u,4));
s.retire();
}
// guest 0x75e78d
{
Step s(m,0x75e78d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e78e
{
Step s(m,0x75e78e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e78f
{
Step s(m,0x75e78f,5);
[[maybe_unused]] const Word t0=0x97d6b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e794
{
Step s(m,0x75e794,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e795
{
Step s(m,0x75e795,5);
return s.call(0x75e780,0x6e15d0,0x75e79a);
}
L75e79a:
// guest 0x75e79a
{
Step s(m,0x75e79a,3);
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
// guest 0x75e79d
{
Step s(m,0x75e79d,1);
return s.ret(0);
}
L75e79e:
// guest 0x75e79e
{
Step s(m,0x75e79e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e79f
{
Step s(m,0x75e79f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e7a0
{
Step s(m,0x75e7a0,6);
s.put(4,4,s.load(0xa6e5c4u,4));
s.retire();
}
// guest 0x75e7a6
{
Step s(m,0x75e7a6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e7a7
{
Step s(m,0x75e7a7,5);
[[maybe_unused]] const Word t0=0x97d6a4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e7ac
{
Step s(m,0x75e7ac,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75e7ad
{
Step s(m,0x75e7ad,5);
return s.call(0x75e780,0x6e15d0,0x75e7b2);
}
L75e7b2:
// guest 0x75e7b2
{
Step s(m,0x75e7b2,3);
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
// guest 0x75e7b5
{
Step s(m,0x75e7b5,1);
return s.ret(0);
}
}
Transfer fn_75f830(Machine& m,u32 pc){
switch(pc){
case 0x75f830:goto L75f830;
case 0x75f83e:goto L75f83e;
case 0x75f860:goto L75f860;
case 0x75f87e:goto L75f87e;
case 0x75f888:goto L75f888;
default: throw Fault{Stop::unknown_pc,pc};
}
L75f830:
// guest 0x75f830
{
Step s(m,0x75f830,3);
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
// guest 0x75f833
{
Step s(m,0x75f833,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f835
{
Step s(m,0x75f835,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f837
{
Step s(m,0x75f837,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f839
{
Step s(m,0x75f839,5);
return s.call(0x75f830,0x5a31f0,0x75f83e);
}
L75f83e:
// guest 0x75f83e
{
Step s(m,0x75f83e,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75f842
{
Step s(m,0x75f842,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x75f846
{
Step s(m,0x75f846,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f847
{
Step s(m,0x75f847,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x75f84b
{
Step s(m,0x75f84b,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x75f84f
{
Step s(m,0x75f84f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f850
{
Step s(m,0x75f850,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75f854
{
Step s(m,0x75f854,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f855
{
Step s(m,0x75f855,5);
[[maybe_unused]] const Word t0=0x97d9f8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f85a
{
Step s(m,0x75f85a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f85b
{
Step s(m,0x75f85b,5);
return s.call(0x75f830,0x6e7c80,0x75f860);
}
L75f860:
// guest 0x75f860
{
Step s(m,0x75f860,3);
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
// guest 0x75f863
{
Step s(m,0x75f863,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75f865
{
Step s(m,0x75f865,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75f86b;
}
// guest 0x75f867
{
Step s(m,0x75f867,3);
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
// guest 0x75f86a
{
Step s(m,0x75f86a,1);
return s.ret(0);
}
L75f86b:
// guest 0x75f86b
{
Step s(m,0x75f86b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75f86f
{
Step s(m,0x75f86f,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x75f873
{
Step s(m,0x75f873,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x75f876
{
Step s(m,0x75f876,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f877
{
Step s(m,0x75f877,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f878
{
Step s(m,0x75f878,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f879
{
Step s(m,0x75f879,5);
return s.call(0x75f830,0x5a31f0,0x75f87e);
}
L75f87e:
// guest 0x75f87e
{
Step s(m,0x75f87e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75f87f
{
Step s(m,0x75f87f,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x75f883
{
Step s(m,0x75f883,5);
return s.call(0x75f830,0x7050a0,0x75f888);
}
L75f888:
// guest 0x75f888
{
Step s(m,0x75f888,3);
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
// guest 0x75f88b
{
Step s(m,0x75f88b,3);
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
// guest 0x75f88e
{
Step s(m,0x75f88e,1);
return s.ret(0);
}
}
Transfer fn_75fc00(Machine& m,u32 pc){
switch(pc){
case 0x75fc00:goto L75fc00;
case 0x75fc48:goto L75fc48;
default: throw Fault{Stop::unknown_pc,pc};
}
L75fc00:
// guest 0x75fc00
{
Step s(m,0x75fc00,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fc01
{
Step s(m,0x75fc01,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x75fc05
{
Step s(m,0x75fc05,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fc06
{
Step s(m,0x75fc06,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fc07
{
Step s(m,0x75fc07,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x75fc09
{
Step s(m,0x75fc09,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x75fc0c
{
Step s(m,0x75fc0c,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L75fc10:
// guest 0x75fc10
{
Step s(m,0x75fc10,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x75fc12
{
Step s(m,0x75fc12,3);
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
// guest 0x75fc15
{
Step s(m,0x75fc15,2);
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
// guest 0x75fc17
{
Step s(m,0x75fc17,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc10;
}
// guest 0x75fc19
{
Step s(m,0x75fc19,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x75fc1b
{
Step s(m,0x75fc1b,2);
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
// guest 0x75fc1d
{
Step s(m,0x75fc1d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(24,4,t0);
s.retire();
}
L75fc20:
// guest 0x75fc20
{
Step s(m,0x75fc20,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x75fc22
{
Step s(m,0x75fc22,3);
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
// guest 0x75fc25
{
Step s(m,0x75fc25,2);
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
// guest 0x75fc27
{
Step s(m,0x75fc27,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc20;
}
// guest 0x75fc29
{
Step s(m,0x75fc29,2);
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
// guest 0x75fc2b
{
Step s(m,0x75fc2b,4);
[[maybe_unused]] const Word t0=add(0xdu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x75fc2f
{
Step s(m,0x75fc2f,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x100u,32));
s.set_flag(516,((t0^0x100u^(t0-0x100u))>>4)&1);
s.set_flag(523,sborrow(t0,0x100u,32));
[[maybe_unused]] const Word t3=sub(t0,0x100u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x75fc35
{
Step s(m,0x75fc35,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L75fc52;
}
// guest 0x75fc37
{
Step s(m,0x75fc37,6);
s.put(8,4,s.load(0xa6e5ccu,4));
s.retire();
}
// guest 0x75fc3d
{
Step s(m,0x75fc3d,5);
[[maybe_unused]] const Word t0=0x97dba8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fc42
{
Step s(m,0x75fc42,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fc43
{
Step s(m,0x75fc43,5);
return s.call(0x75fc00,0x6e0f80,0x75fc48);
}
L75fc48:
// guest 0x75fc48
{
Step s(m,0x75fc48,3);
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
// guest 0x75fc4b
{
Step s(m,0x75fc4b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75fc4c
{
Step s(m,0x75fc4c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75fc4d
{
Step s(m,0x75fc4d,3);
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
// guest 0x75fc50
{
Step s(m,0x75fc50,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75fc51
{
Step s(m,0x75fc51,1);
return s.ret(0);
}
L75fc52:
// guest 0x75fc52
{
Step s(m,0x75fc52,2);
s.put(24,4,s.reg(12,4));
s.retire();
}
// guest 0x75fc54
{
Step s(m,0x75fc54,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x75fc56
{
Step s(m,0x75fc56,2);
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
L75fc58:
// guest 0x75fc58
{
Step s(m,0x75fc58,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x75fc5a
{
Step s(m,0x75fc5a,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x75fc5d
{
Step s(m,0x75fc5d,3);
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
// guest 0x75fc60
{
Step s(m,0x75fc60,2);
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
// guest 0x75fc62
{
Step s(m,0x75fc62,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc58;
}
// guest 0x75fc64
{
Step s(m,0x75fc64,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(28,4,t1);
s.retire();
}
// guest 0x75fc67
{
Step s(m,0x75fc67,2);
s.put(24,4,s.reg(28,4));
s.retire();
}
// guest 0x75fc69
{
Step s(m,0x75fc69,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x75fc6b
{
Step s(m,0x75fc6b,2);
s.set_flag(512,less(s.reg(24,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(20,4)^(s.reg(24,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(20,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x75fc6d
{
Step s(m,0x75fc6d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L75fc70:
// guest 0x75fc70
{
Step s(m,0x75fc70,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x75fc72
{
Step s(m,0x75fc72,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x75fc75
{
Step s(m,0x75fc75,3);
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
// guest 0x75fc78
{
Step s(m,0x75fc78,2);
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
// guest 0x75fc7a
{
Step s(m,0x75fc7a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc70;
}
// guest 0x75fc7c
{
Step s(m,0x75fc7c,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x75fc7e
{
Step s(m,0x75fc7e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(8,1),8));
s.set_flag(516,((t1^s.reg(8,1)^(t1-s.reg(8,1)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,1),8));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,1),8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x75fc80
{
Step s(m,0x75fc80,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L75fc92;
}
L75fc82:
// guest 0x75fc82
{
Step s(m,0x75fc82,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x2eu,8));
s.set_flag(516,((t1^0x2eu^(t1-0x2eu))>>4)&1);
s.set_flag(523,sborrow(t1,0x2eu,8));
[[maybe_unused]] const Word t4=sub(t1,0x2eu,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x75fc85
{
Step s(m,0x75fc85,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc8a;
}
// guest 0x75fc87
{
Step s(m,0x75fc87,3);
[[maybe_unused]] const Word t0=0x5cu;
s.store(s.reg(4,4),1,t0);
s.retire();
}
L75fc8a:
// guest 0x75fc8a
{
Step s(m,0x75fc8a,3);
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
// guest 0x75fc8d
{
Step s(m,0x75fc8d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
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
// guest 0x75fc90
{
Step s(m,0x75fc90,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc82;
}
L75fc92:
// guest 0x75fc92
{
Step s(m,0x75fc92,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x75fc94
{
Step s(m,0x75fc94,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(24,4,t0);
s.retire();
}
L75fc97:
// guest 0x75fc97
{
Step s(m,0x75fc97,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x75fc99
{
Step s(m,0x75fc99,3);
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
// guest 0x75fc9c
{
Step s(m,0x75fc9c,2);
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
// guest 0x75fc9e
{
Step s(m,0x75fc9e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fc97;
}
// guest 0x75fca0
{
Step s(m,0x75fca0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x75fca1
{
Step s(m,0x75fca1,2);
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
// guest 0x75fca3
{
Step s(m,0x75fca3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75fca4
{
Step s(m,0x75fca4,2);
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
// guest 0x75fca6
{
Step s(m,0x75fca6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x75fca7
{
Step s(m,0x75fca7,1);
return s.ret(0);
}
}
Transfer fn_75fdb0(Machine& m,u32 pc){
switch(pc){
case 0x75fdb0:goto L75fdb0;
case 0x75fdd3:goto L75fdd3;
case 0x75fded:goto L75fded;
default: throw Fault{Stop::unknown_pc,pc};
}
L75fdb0:
// guest 0x75fdb0
{
Step s(m,0x75fdb0,3);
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
// guest 0x75fdb3
{
Step s(m,0x75fdb3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x75fdb7
{
Step s(m,0x75fdb7,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x75fdba
{
Step s(m,0x75fdba,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fdbb
{
Step s(m,0x75fdbb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x75fdbf
{
Step s(m,0x75fdbf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fdc0
{
Step s(m,0x75fdc0,5);
[[maybe_unused]] const Word t0=0x97dbb8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fdc5
{
Step s(m,0x75fdc5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fdc6
{
Step s(m,0x75fdc6,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x75fdce
{
Step s(m,0x75fdce,5);
return s.call(0x75fdb0,0x6e7c80,0x75fdd3);
}
L75fdd3:
// guest 0x75fdd3
{
Step s(m,0x75fdd3,3);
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
// guest 0x75fdd6
{
Step s(m,0x75fdd6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75fdd8
{
Step s(m,0x75fdd8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fdde;
}
// guest 0x75fdda
{
Step s(m,0x75fdda,3);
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
// guest 0x75fddd
{
Step s(m,0x75fddd,1);
return s.ret(0);
}
L75fdde:
// guest 0x75fdde
{
Step s(m,0x75fdde,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x75fde2
{
Step s(m,0x75fde2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fde3
{
Step s(m,0x75fde3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x75fde7
{
Step s(m,0x75fde7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x75fde8
{
Step s(m,0x75fde8,5);
return s.call(0x75fdb0,0x75fcb0,0x75fded);
}
L75fded:
// guest 0x75fded
{
Step s(m,0x75fded,3);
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
// guest 0x75fdf0
{
Step s(m,0x75fdf0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x75fdf2
{
Step s(m,0x75fdf2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fdf9;
}
// guest 0x75fdf4
{
Step s(m,0x75fdf4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75fdf5
{
Step s(m,0x75fdf5,3);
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
// guest 0x75fdf8
{
Step s(m,0x75fdf8,1);
return s.ret(0);
}
L75fdf9:
// guest 0x75fdf9
{
Step s(m,0x75fdf9,3);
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
// guest 0x75fdfc
{
Step s(m,0x75fdfc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L75fe0e;
}
// guest 0x75fdfe
{
Step s(m,0x75fdfe,6);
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
// guest 0x75fe04
{
Step s(m,0x75fe04,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x75fe09
{
Step s(m,0x75fe09,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75fe0a
{
Step s(m,0x75fe0a,3);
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
// guest 0x75fe0d
{
Step s(m,0x75fe0d,1);
return s.ret(0);
}
L75fe0e:
// guest 0x75fe0e
{
Step s(m,0x75fe0e,3);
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
// guest 0x75fe11
{
Step s(m,0x75fe11,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x75fe13
{
Step s(m,0x75fe13,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x75fe14
{
Step s(m,0x75fe14,3);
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
// guest 0x75fe17
{
Step s(m,0x75fe17,1);
return s.ret(0);
}
}
}
