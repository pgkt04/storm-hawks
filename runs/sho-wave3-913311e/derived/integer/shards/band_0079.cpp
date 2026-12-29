#include "machine.hpp"
namespace pcode::integer {
Transfer fn_790320(Machine& m,u32 pc){
switch(pc){
case 0x790320:goto L790320;
case 0x790345:goto L790345;
case 0x79037f:goto L79037f;
case 0x7903db:goto L7903db;
case 0x7904a8:goto L7904a8;
default: throw Fault{Stop::unknown_pc,pc};
}
L790320:
// guest 0x790320
{
Step s(m,0x790320,3);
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
// guest 0x790323
{
Step s(m,0x790323,5);
s.put(0,4,s.load(0xa18a34u,4));
s.retire();
}
// guest 0x790328
{
Step s(m,0x790328,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79032a
{
Step s(m,0x79032a,5);
[[maybe_unused]] const Word t0=0x984f38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79032f
{
Step s(m,0x79032f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790330
{
Step s(m,0x790330,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x790338
{
Step s(m,0x790338,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x790340
{
Step s(m,0x790340,5);
return s.call(0x790320,0x6e1970,0x790345);
}
L790345:
// guest 0x790345
{
Step s(m,0x790345,3);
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
// guest 0x790348
{
Step s(m,0x790348,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79034a
{
Step s(m,0x79034a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790352;
}
L79034c:
// guest 0x79034c
{
Step s(m,0x79034c,2);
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
// guest 0x79034e
{
Step s(m,0x79034e,3);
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
// guest 0x790351
{
Step s(m,0x790351,1);
return s.ret(0);
}
L790352:
// guest 0x790352
{
Step s(m,0x790352,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x790356
{
Step s(m,0x790356,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790357
{
Step s(m,0x790357,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79035b
{
Step s(m,0x79035b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79035c
{
Step s(m,0x79035c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x790360
{
Step s(m,0x790360,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790361
{
Step s(m,0x790361,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x790365
{
Step s(m,0x790365,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790366
{
Step s(m,0x790366,4);
[[maybe_unused]] const Word t0=add(0x38u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x79036a
{
Step s(m,0x79036a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79036e
{
Step s(m,0x79036e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79036f
{
Step s(m,0x79036f,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x790373
{
Step s(m,0x790373,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790374
{
Step s(m,0x790374,5);
[[maybe_unused]] const Word t0=0x985014u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790379
{
Step s(m,0x790379,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79037a
{
Step s(m,0x79037a,5);
return s.call(0x790320,0x6e7cb0,0x79037f);
}
L79037f:
// guest 0x79037f
{
Step s(m,0x79037f,3);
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
// guest 0x790382
{
Step s(m,0x790382,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790384
{
Step s(m,0x790384,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79034c;
}
// guest 0x790386
{
Step s(m,0x790386,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79038a
{
Step s(m,0x79038a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x79038e
{
Step s(m,0x79038e,2);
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
// guest 0x790390
{
Step s(m,0x790390,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L790398;
}
// guest 0x790392
{
Step s(m,0x790392,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x790394
{
Step s(m,0x790394,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L790398:
// guest 0x790398
{
Step s(m,0x790398,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79039a
{
Step s(m,0x79039a,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903aa;
}
// guest 0x79039c
{
Step s(m,0x79039c,2);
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
// guest 0x79039e
{
Step s(m,0x79039e,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7903a2
{
Step s(m,0x7903a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903aa;
}
// guest 0x7903a4
{
Step s(m,0x7903a4,2);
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
// guest 0x7903a6
{
Step s(m,0x7903a6,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L7903aa:
// guest 0x7903aa
{
Step s(m,0x7903aa,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7903ab
{
Step s(m,0x7903ab,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7903af
{
Step s(m,0x7903af,2);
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
// guest 0x7903b1
{
Step s(m,0x7903b1,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903c1;
}
// guest 0x7903b3
{
Step s(m,0x7903b3,2);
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
// guest 0x7903b5
{
Step s(m,0x7903b5,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7903b9
{
Step s(m,0x7903b9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903c1;
}
// guest 0x7903bb
{
Step s(m,0x7903bb,2);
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
// guest 0x7903bd
{
Step s(m,0x7903bd,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
L7903c1:
// guest 0x7903c1
{
Step s(m,0x7903c1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7903c2
{
Step s(m,0x7903c2,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x7903c6
{
Step s(m,0x7903c6,2);
s.set_flag(512,less(s.reg(0,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(28,4)^(s.reg(0,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(28,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7903c8
{
Step s(m,0x7903c8,3);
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
// guest 0x7903cb
{
Step s(m,0x7903cb,2);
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
// guest 0x7903cd
{
Step s(m,0x7903cd,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7903d1
{
Step s(m,0x7903d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903e4;
}
// guest 0x7903d3
{
Step s(m,0x7903d3,2);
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
// guest 0x7903d5
{
Step s(m,0x7903d5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7903d6
{
Step s(m,0x7903d6,5);
return s.call(0x790320,0x7050a0,0x7903db);
}
L7903db:
// guest 0x7903db
{
Step s(m,0x7903db,3);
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
// guest 0x7903de
{
Step s(m,0x7903de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7903df
{
Step s(m,0x7903df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7903e0
{
Step s(m,0x7903e0,3);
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
// guest 0x7903e3
{
Step s(m,0x7903e3,1);
return s.ret(0);
}
L7903e4:
// guest 0x7903e4
{
Step s(m,0x7903e4,2);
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
// guest 0x7903e6
{
Step s(m,0x7903e6,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7903ee
{
Step s(m,0x7903ee,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L79049e;
}
// guest 0x7903f4
{
Step s(m,0x7903f4,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7903f5
{
Step s(m,0x7903f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L7903f6:
// guest 0x7903f6
{
Step s(m,0x7903f6,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7903fa
{
Step s(m,0x7903fa,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7903fe
{
Step s(m,0x7903fe,2);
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
// guest 0x790400
{
Step s(m,0x790400,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x790403
{
Step s(m,0x790403,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x790405
{
Step s(m,0x790405,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L79041b;
}
L790407:
// guest 0x790407
{
Step s(m,0x790407,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x790409
{
Step s(m,0x790409,2);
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
// guest 0x79040b
{
Step s(m,0x79040b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79041f;
}
// guest 0x79040d
{
Step s(m,0x79040d,3);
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
// guest 0x790410
{
Step s(m,0x790410,3);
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
// guest 0x790413
{
Step s(m,0x790413,3);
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
// guest 0x790416
{
Step s(m,0x790416,3);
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
// guest 0x790419
{
Step s(m,0x790419,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790407;
}
L79041b:
// guest 0x79041b
{
Step s(m,0x79041b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79041d
{
Step s(m,0x79041d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79047c;
}
L79041f:
// guest 0x79041f
{
Step s(m,0x79041f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x790422
{
Step s(m,0x790422,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x790425
{
Step s(m,0x790425,2);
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
// guest 0x790427
{
Step s(m,0x790427,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79046e;
}
// guest 0x790429
{
Step s(m,0x790429,3);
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
// guest 0x79042c
{
Step s(m,0x79042c,3);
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
// guest 0x79042f
{
Step s(m,0x79042f,3);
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
// guest 0x790432
{
Step s(m,0x790432,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790434
{
Step s(m,0x790434,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79047c;
}
// guest 0x790436
{
Step s(m,0x790436,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x790439
{
Step s(m,0x790439,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x79043c
{
Step s(m,0x79043c,2);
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
// guest 0x79043e
{
Step s(m,0x79043e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79046e;
}
// guest 0x790440
{
Step s(m,0x790440,3);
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
// guest 0x790443
{
Step s(m,0x790443,3);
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
// guest 0x790446
{
Step s(m,0x790446,3);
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
// guest 0x790449
{
Step s(m,0x790449,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79044b
{
Step s(m,0x79044b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79047c;
}
// guest 0x79044d
{
Step s(m,0x79044d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x790450
{
Step s(m,0x790450,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x790453
{
Step s(m,0x790453,2);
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
// guest 0x790455
{
Step s(m,0x790455,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79046e;
}
// guest 0x790457
{
Step s(m,0x790457,3);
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
// guest 0x79045a
{
Step s(m,0x79045a,3);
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
// guest 0x79045d
{
Step s(m,0x79045d,3);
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
// guest 0x790460
{
Step s(m,0x790460,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790462
{
Step s(m,0x790462,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79047c;
}
// guest 0x790464
{
Step s(m,0x790464,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x790467
{
Step s(m,0x790467,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(0,4,zext(t0,8,32));
s.retire();
}
// guest 0x79046a
{
Step s(m,0x79046a,2);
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
// guest 0x79046c
{
Step s(m,0x79046c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79047c;
}
L79046e:
// guest 0x79046e
{
Step s(m,0x79046e,2);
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
// guest 0x790470
{
Step s(m,0x790470,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x790475
{
Step s(m,0x790475,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L79047e;
}
// guest 0x790477
{
Step s(m,0x790477,3);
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
// guest 0x79047a
{
Step s(m,0x79047a,2);
s.retire();
goto L79047e;
}
L79047c:
// guest 0x79047c
{
Step s(m,0x79047c,2);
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
L79047e:
// guest 0x79047e
{
Step s(m,0x79047e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790480
{
Step s(m,0x790480,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79048b;
}
// guest 0x790482
{
Step s(m,0x790482,5);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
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
// guest 0x790487
{
Step s(m,0x790487,2);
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
// guest 0x790489
{
Step s(m,0x790489,2);
s.retire();
goto L79048e;
}
L79048b:
// guest 0x79048b
{
Step s(m,0x79048b,3);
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
L79048e:
// guest 0x79048e
{
Step s(m,0x79048e,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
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
// guest 0x790492
{
Step s(m,0x790492,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x790496
{
Step s(m,0x790496,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7903f6;
}
// guest 0x79049c
{
Step s(m,0x79049c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x79049d
{
Step s(m,0x79049d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L79049e:
// guest 0x79049e
{
Step s(m,0x79049e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7904a2
{
Step s(m,0x7904a2,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7904a3
{
Step s(m,0x7904a3,5);
return s.call(0x790320,0x7050a0,0x7904a8);
}
L7904a8:
// guest 0x7904a8
{
Step s(m,0x7904a8,3);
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
// guest 0x7904ab
{
Step s(m,0x7904ab,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7904ac
{
Step s(m,0x7904ac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7904ad
{
Step s(m,0x7904ad,3);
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
// guest 0x7904b0
{
Step s(m,0x7904b0,1);
return s.ret(0);
}
}
Transfer fn_790b90(Machine& m,u32 pc){
switch(pc){
case 0x790b90:goto L790b90;
case 0x790bc9:goto L790bc9;
case 0x790bea:goto L790bea;
case 0x790bff:goto L790bff;
default: throw Fault{Stop::unknown_pc,pc};
}
L790b90:
// guest 0x790b90
{
Step s(m,0x790b90,3);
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
// guest 0x790b93
{
Step s(m,0x790b93,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790b94
{
Step s(m,0x790b94,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x790b98
{
Step s(m,0x790b98,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790b99
{
Step s(m,0x790b99,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x790b9d
{
Step s(m,0x790b9d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790b9e
{
Step s(m,0x790b9e,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x790ba2
{
Step s(m,0x790ba2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x790ba6
{
Step s(m,0x790ba6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790ba7
{
Step s(m,0x790ba7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x790bab
{
Step s(m,0x790bab,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790bac
{
Step s(m,0x790bac,2);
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
// guest 0x790bae
{
Step s(m,0x790bae,5);
[[maybe_unused]] const Word t0=0x985184u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790bb3
{
Step s(m,0x790bb3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790bb4
{
Step s(m,0x790bb4,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x790bb8
{
Step s(m,0x790bb8,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x790bbc
{
Step s(m,0x790bbc,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x790bc0
{
Step s(m,0x790bc0,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x790bc4
{
Step s(m,0x790bc4,5);
return s.call(0x790b90,0x6e7cb0,0x790bc9);
}
L790bc9:
// guest 0x790bc9
{
Step s(m,0x790bc9,3);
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
// guest 0x790bcc
{
Step s(m,0x790bcc,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790bce
{
Step s(m,0x790bce,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790bed;
}
// guest 0x790bd0
{
Step s(m,0x790bd0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x790bd4
{
Step s(m,0x790bd4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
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
// guest 0x790bd8
{
Step s(m,0x790bd8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790bf4;
}
// guest 0x790bda
{
Step s(m,0x790bda,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x790bdf
{
Step s(m,0x790bdf,5);
[[maybe_unused]] const Word t0=0x985158u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790be4
{
Step s(m,0x790be4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790be5
{
Step s(m,0x790be5,5);
return s.call(0x790b90,0x6e0f80,0x790bea);
}
L790bea:
// guest 0x790bea
{
Step s(m,0x790bea,3);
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
L790bed:
// guest 0x790bed
{
Step s(m,0x790bed,2);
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
// guest 0x790bef
{
Step s(m,0x790bef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x790bf0
{
Step s(m,0x790bf0,3);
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
// guest 0x790bf3
{
Step s(m,0x790bf3,1);
return s.ret(0);
}
L790bf4:
// guest 0x790bf4
{
Step s(m,0x790bf4,5);
[[maybe_unused]] const Word t0=0x100u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790bf9
{
Step s(m,0x790bf9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790bfa
{
Step s(m,0x790bfa,5);
return s.call(0x790b90,0x6ec9b0,0x790bff);
}
L790bff:
// guest 0x790bff
{
Step s(m,0x790bff,3);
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
// guest 0x790c02
{
Step s(m,0x790c02,2);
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
// guest 0x790c04
{
Step s(m,0x790c04,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790bed;
}
// guest 0x790c06
{
Step s(m,0x790c06,2);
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
// guest 0x790c08
{
Step s(m,0x790c08,2);
s.retire();
goto L790c10;
}
L790c10:
// guest 0x790c10
{
Step s(m,0x790c10,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(4,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x790c14
{
Step s(m,0x790c14,3);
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
// guest 0x790c17
{
Step s(m,0x790c17,6);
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
// guest 0x790c1d
{
Step s(m,0x790c1d,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L790c10;
}
// guest 0x790c1f
{
Step s(m,0x790c1f,2);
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
// guest 0x790c21
{
Step s(m,0x790c21,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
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
// guest 0x790c25
{
Step s(m,0x790c25,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L790c4d;
}
// guest 0x790c27
{
Step s(m,0x790c27,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790c28
{
Step s(m,0x790c28,2);
s.retire();
goto L790c30;
}
L790c30:
// guest 0x790c30
{
Step s(m,0x790c30,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x790c34
{
Step s(m,0x790c34,4);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,4,zext(t2,8,32));
s.retire();
}
// guest 0x790c38
{
Step s(m,0x790c38,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x790c3c
{
Step s(m,0x790c3c,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x790c3f
{
Step s(m,0x790c3f,3);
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
// guest 0x790c42
{
Step s(m,0x790c42,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(12,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x790c46
{
Step s(m,0x790c46,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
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
// guest 0x790c4a
{
Step s(m,0x790c4a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L790c30;
}
// guest 0x790c4c
{
Step s(m,0x790c4c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L790c4d:
// guest 0x790c4d
{
Step s(m,0x790c4d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x790c4e
{
Step s(m,0x790c4e,3);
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
// guest 0x790c51
{
Step s(m,0x790c51,1);
return s.ret(0);
}
}
Transfer fn_790e70(Machine& m,u32 pc){
switch(pc){
case 0x790e70:goto L790e70;
default: throw Fault{Stop::unknown_pc,pc};
}
L790e70:
// guest 0x790e70
{
Step s(m,0x790e70,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790e71
{
Step s(m,0x790e71,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790e72
{
Step s(m,0x790e72,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x790e76
{
Step s(m,0x790e76,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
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
// guest 0x790e7a
{
Step s(m,0x790e7a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790e7b
{
Step s(m,0x790e7b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x790e7f
{
Step s(m,0x790e7f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790e80
{
Step s(m,0x790e80,5);
s.put(0,4,0x0u);
s.retire();
}
// guest 0x790e85
{
Step s(m,0x790e85,6);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L790f5c;
}
// guest 0x790e8b
{
Step s(m,0x790e8b,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x790e8f
{
Step s(m,0x790e8f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x790e91
{
Step s(m,0x790e91,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x790e95
{
Step s(m,0x790e95,2);
s.retire();
goto L790ea0;
}
L790ea0:
// guest 0x790ea0
{
Step s(m,0x790ea0,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x790ea4
{
Step s(m,0x790ea4,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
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
// guest 0x790ea7
{
Step s(m,0x790ea7,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790f4f;
}
// guest 0x790ead
{
Step s(m,0x790ead,3);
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
// guest 0x790eb0
{
Step s(m,0x790eb0,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f5f;
}
// guest 0x790eb6
{
Step s(m,0x790eb6,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x790eba
{
Step s(m,0x790eba,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xffffffffu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x790ebd
{
Step s(m,0x790ebd,3);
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
// guest 0x790ec0
{
Step s(m,0x790ec0,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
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
// guest 0x790ec3
{
Step s(m,0x790ec3,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
// guest 0x790ec7
{
Step s(m,0x790ec7,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L790ee4;
}
// guest 0x790ec9
{
Step s(m,0x790ec9,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L790ed0:
// guest 0x790ed0
{
Step s(m,0x790ed0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x790ed2
{
Step s(m,0x790ed2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(28,4),t1,32));
s.set_flag(516,((s.reg(28,4)^t1^(s.reg(28,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(28,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x790ed4
{
Step s(m,0x790ed4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790ee8;
}
// guest 0x790ed6
{
Step s(m,0x790ed6,3);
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
// guest 0x790ed9
{
Step s(m,0x790ed9,3);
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
// guest 0x790edc
{
Step s(m,0x790edc,3);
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
// guest 0x790edf
{
Step s(m,0x790edf,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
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
// guest 0x790ee2
{
Step s(m,0x790ee2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790ed0;
}
L790ee4:
// guest 0x790ee4
{
Step s(m,0x790ee4,2);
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
// guest 0x790ee6
{
Step s(m,0x790ee6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f45;
}
L790ee8:
// guest 0x790ee8
{
Step s(m,0x790ee8,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x790eeb
{
Step s(m,0x790eeb,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x790eee
{
Step s(m,0x790eee,2);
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
// guest 0x790ef0
{
Step s(m,0x790ef0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790f37;
}
// guest 0x790ef2
{
Step s(m,0x790ef2,3);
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
// guest 0x790ef5
{
Step s(m,0x790ef5,3);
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
// guest 0x790ef8
{
Step s(m,0x790ef8,3);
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
// guest 0x790efb
{
Step s(m,0x790efb,2);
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
// guest 0x790efd
{
Step s(m,0x790efd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f45;
}
// guest 0x790eff
{
Step s(m,0x790eff,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f02
{
Step s(m,0x790f02,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f05
{
Step s(m,0x790f05,2);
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
// guest 0x790f07
{
Step s(m,0x790f07,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790f37;
}
// guest 0x790f09
{
Step s(m,0x790f09,3);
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
// guest 0x790f0c
{
Step s(m,0x790f0c,3);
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
// guest 0x790f0f
{
Step s(m,0x790f0f,3);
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
// guest 0x790f12
{
Step s(m,0x790f12,2);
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
// guest 0x790f14
{
Step s(m,0x790f14,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f45;
}
// guest 0x790f16
{
Step s(m,0x790f16,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f19
{
Step s(m,0x790f19,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f1c
{
Step s(m,0x790f1c,2);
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
// guest 0x790f1e
{
Step s(m,0x790f1e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L790f37;
}
// guest 0x790f20
{
Step s(m,0x790f20,3);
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
// guest 0x790f23
{
Step s(m,0x790f23,3);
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
// guest 0x790f26
{
Step s(m,0x790f26,3);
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
// guest 0x790f29
{
Step s(m,0x790f29,2);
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
// guest 0x790f2b
{
Step s(m,0x790f2b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f45;
}
// guest 0x790f2d
{
Step s(m,0x790f2d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(8,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f30
{
Step s(m,0x790f30,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x790f33
{
Step s(m,0x790f33,2);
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
// guest 0x790f35
{
Step s(m,0x790f35,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f45;
}
L790f37:
// guest 0x790f37
{
Step s(m,0x790f37,2);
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
// guest 0x790f39
{
Step s(m,0x790f39,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x790f3e
{
Step s(m,0x790f3e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L790f47;
}
// guest 0x790f40
{
Step s(m,0x790f40,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_or(s.reg(4,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x790f43
{
Step s(m,0x790f43,2);
s.retire();
goto L790f47;
}
L790f45:
// guest 0x790f45
{
Step s(m,0x790f45,2);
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
L790f47:
// guest 0x790f47
{
Step s(m,0x790f47,2);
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
// guest 0x790f49
{
Step s(m,0x790f49,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790f5f;
}
// guest 0x790f4b
{
Step s(m,0x790f4b,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L790f4f:
// guest 0x790f4f
{
Step s(m,0x790f4f,3);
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
// guest 0x790f52
{
Step s(m,0x790f52,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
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
// guest 0x790f56
{
Step s(m,0x790f56,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L790ea0;
}
L790f5c:
// guest 0x790f5c
{
Step s(m,0x790f5c,3);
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
L790f5f:
// guest 0x790f5f
{
Step s(m,0x790f5f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x790f60
{
Step s(m,0x790f60,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x790f61
{
Step s(m,0x790f61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x790f62
{
Step s(m,0x790f62,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x790f63
{
Step s(m,0x790f63,1);
return s.ret(0);
}
}
Transfer fn_790f70(Machine& m,u32 pc){
switch(pc){
case 0x790f70:goto L790f70;
case 0x790f8d:goto L790f8d;
default: throw Fault{Stop::unknown_pc,pc};
}
L790f70:
// guest 0x790f70
{
Step s(m,0x790f70,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f71
{
Step s(m,0x790f71,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f72
{
Step s(m,0x790f72,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f73
{
Step s(m,0x790f73,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x790f75
{
Step s(m,0x790f75,2);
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
// guest 0x790f77
{
Step s(m,0x790f77,2);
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
// guest 0x790f79
{
Step s(m,0x790f79,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
// guest 0x790f7b
{
Step s(m,0x790f7b,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L790fa5;
}
// guest 0x790f7d
{
Step s(m,0x790f7d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L790f80:
// guest 0x790f80
{
Step s(m,0x790f80,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x790f84
{
Step s(m,0x790f84,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f85
{
Step s(m,0x790f85,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f86
{
Step s(m,0x790f86,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f87
{
Step s(m,0x790f87,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x790f88
{
Step s(m,0x790f88,5);
return s.call(0x790f70,0x790e70,0x790f8d);
}
L790f8d:
// guest 0x790f8d
{
Step s(m,0x790f8d,3);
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
// guest 0x790f90
{
Step s(m,0x790f90,3);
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
// guest 0x790f93
{
Step s(m,0x790f93,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L790fa5;
}
// guest 0x790f95
{
Step s(m,0x790f95,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x790f98
{
Step s(m,0x790f98,2);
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
// guest 0x790f9a
{
Step s(m,0x790f9a,2);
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
// guest 0x790f9c
{
Step s(m,0x790f9c,2);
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
// guest 0x790f9e
{
Step s(m,0x790f9e,3);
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
// guest 0x790fa1
{
Step s(m,0x790fa1,2);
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
// guest 0x790fa3
{
Step s(m,0x790fa3,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L790f80;
}
L790fa5:
// guest 0x790fa5
{
Step s(m,0x790fa5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x790fa6
{
Step s(m,0x790fa6,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x790fa8
{
Step s(m,0x790fa8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x790fa9
{
Step s(m,0x790fa9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x790faa
{
Step s(m,0x790faa,1);
return s.ret(0);
}
}
Transfer fn_797cf0(Machine& m,u32 pc){
switch(pc){
case 0x797cf0:goto L797cf0;
default: throw Fault{Stop::unknown_pc,pc};
}
L797cf0:
// guest 0x797cf0
{
Step s(m,0x797cf0,2);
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
// guest 0x797cf2
{
Step s(m,0x797cf2,10);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xd0u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797cfc
{
Step s(m,0x797cfc,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=0xf3bcc908u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d03
{
Step s(m,0x797d03,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=0x6a09e667u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d0a
{
Step s(m,0x797d0a,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=0x84caa73bu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d11
{
Step s(m,0x797d11,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=0xbb67ae85u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d18
{
Step s(m,0x797d18,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=0xfe94f82bu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d1f
{
Step s(m,0x797d1f,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=0x3c6ef372u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d26
{
Step s(m,0x797d26,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=0x5f1d36f1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d2d
{
Step s(m,0x797d2d,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=0xa54ff53au;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d34
{
Step s(m,0x797d34,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=0xade682d1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d3b
{
Step s(m,0x797d3b,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=0x510e527fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d42
{
Step s(m,0x797d42,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=0x2b3e6c1fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d49
{
Step s(m,0x797d49,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=0x9b05688cu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d50
{
Step s(m,0x797d50,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=0xfb41bd6bu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d57
{
Step s(m,0x797d57,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x3cu,32);
[[maybe_unused]] const Word t1=0x1f83d9abu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d5e
{
Step s(m,0x797d5e,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x40u,32);
[[maybe_unused]] const Word t1=0x137e2179u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d65
{
Step s(m,0x797d65,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x44u,32);
[[maybe_unused]] const Word t1=0x5be0cd19u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d6c
{
Step s(m,0x797d6c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x48u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d6f
{
Step s(m,0x797d6f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d72
{
Step s(m,0x797d72,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xd4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d78
{
Step s(m,0x797d78,10);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xd8u,32);
[[maybe_unused]] const Word t1=0x40u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x797d82
{
Step s(m,0x797d82,1);
return s.ret(0);
}
}
Transfer fn_797f00(Machine& m,u32 pc){
switch(pc){
case 0x797f00:goto L797f00;
case 0x797f34:goto L797f34;
case 0x797f3a:goto L797f3a;
case 0x797f47:goto L797f47;
case 0x797f5c:goto L797f5c;
case 0x797fef:goto L797fef;
default: throw Fault{Stop::unknown_pc,pc};
}
L797f00:
// guest 0x797f00
{
Step s(m,0x797f00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f01
{
Step s(m,0x797f01,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x797f04
{
Step s(m,0x797f04,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f07
{
Step s(m,0x797f07,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f08
{
Step s(m,0x797f08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x48u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x797f0b
{
Step s(m,0x797f0b,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x797f0d
{
Step s(m,0x797f0d,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x797f10
{
Step s(m,0x797f10,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x7fu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x797f13
{
Step s(m,0x797f13,5);
[[maybe_unused]] const Word t0=add(0x50u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x80u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x797f18
{
Step s(m,0x797f18,3);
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
// guest 0x797f1b
{
Step s(m,0x797f1b,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x70u,32));
s.set_flag(516,((t0^0x70u^(t0-0x70u))>>4)&1);
s.set_flag(523,sborrow(t0,0x70u,32));
[[maybe_unused]] const Word t3=sub(t0,0x70u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x797f1e
{
Step s(m,0x797f1e,4);
[[maybe_unused]] const Word t0=add(0x50u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x797f22
{
Step s(m,0x797f22,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L797f4c;
}
// guest 0x797f24
{
Step s(m,0x797f24,5);
s.put(4,4,0x80u);
s.retire();
}
// guest 0x797f29
{
Step s(m,0x797f29,2);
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
// guest 0x797f2b
{
Step s(m,0x797f2b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f2c
{
Step s(m,0x797f2c,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f2e
{
Step s(m,0x797f2e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f2f
{
Step s(m,0x797f2f,5);
return s.call(0x797f00,0x695020,0x797f34);
}
L797f34:
// guest 0x797f34
{
Step s(m,0x797f34,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f35
{
Step s(m,0x797f35,5);
return s.call(0x797f00,0x7913b0,0x797f3a);
}
L797f3a:
// guest 0x797f3a
{
Step s(m,0x797f3a,2);
[[maybe_unused]] const Word t0=0x70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f3c
{
Step s(m,0x797f3c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x50u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x797f3f
{
Step s(m,0x797f3f,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f41
{
Step s(m,0x797f41,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f42
{
Step s(m,0x797f42,5);
return s.call(0x797f00,0x695020,0x797f47);
}
L797f47:
// guest 0x797f47
{
Step s(m,0x797f47,3);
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
// guest 0x797f4a
{
Step s(m,0x797f4a,2);
s.retire();
goto L797f5f;
}
L797f4c:
// guest 0x797f4c
{
Step s(m,0x797f4c,5);
s.put(4,4,0x70u);
s.retire();
}
// guest 0x797f51
{
Step s(m,0x797f51,2);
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
// guest 0x797f53
{
Step s(m,0x797f53,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f54
{
Step s(m,0x797f54,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f56
{
Step s(m,0x797f56,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f57
{
Step s(m,0x797f57,5);
return s.call(0x797f00,0x695020,0x797f5c);
}
L797f5c:
// guest 0x797f5c
{
Step s(m,0x797f5c,3);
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
L797f5f:
// guest 0x797f5f
{
Step s(m,0x797f5f,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x797f63
{
Step s(m,0x797f63,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x797f65
{
Step s(m,0x797f65,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x797f68
{
Step s(m,0x797f68,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc8u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797f6e
{
Step s(m,0x797f6e,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x797f70
{
Step s(m,0x797f70,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x797f72
{
Step s(m,0x797f72,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x797f75
{
Step s(m,0x797f75,3);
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
// guest 0x797f78
{
Step s(m,0x797f78,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc9u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797f7e
{
Step s(m,0x797f7e,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcau,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797f84
{
Step s(m,0x797f84,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcbu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797f8a
{
Step s(m,0x797f8a,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x797f8c
{
Step s(m,0x797f8c,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x797f8e
{
Step s(m,0x797f8e,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x797f90
{
Step s(m,0x797f90,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x797f93
{
Step s(m,0x797f93,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x797f96
{
Step s(m,0x797f96,3);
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
// guest 0x797f99
{
Step s(m,0x797f99,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x797f9a
{
Step s(m,0x797f9a,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc0u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fa1
{
Step s(m,0x797fa1,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc1u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fa8
{
Step s(m,0x797fa8,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc2u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797faf
{
Step s(m,0x797faf,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc3u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fb6
{
Step s(m,0x797fb6,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fbd
{
Step s(m,0x797fbd,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc5u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fc4
{
Step s(m,0x797fc4,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc6u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fcb
{
Step s(m,0x797fcb,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xc7u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fd2
{
Step s(m,0x797fd2,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xccu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fd8
{
Step s(m,0x797fd8,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcdu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fde
{
Step s(m,0x797fde,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xceu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fe4
{
Step s(m,0x797fe4,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcfu,32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797fea
{
Step s(m,0x797fea,5);
return s.call(0x797f00,0x7913b0,0x797fef);
}
L797fef:
// guest 0x797fef
{
Step s(m,0x797fef,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x797ff3
{
Step s(m,0x797ff3,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(28,4),1,t0);
s.retire();
}
// guest 0x797ff5
{
Step s(m,0x797ff5,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xeu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x797ff9
{
Step s(m,0x797ff9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x797ffc
{
Step s(m,0x797ffc,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xdu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798000
{
Step s(m,0x798000,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798003
{
Step s(m,0x798003,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798007
{
Step s(m,0x798007,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79800a
{
Step s(m,0x79800a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xbu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79800e
{
Step s(m,0x79800e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798011
{
Step s(m,0x798011,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xau,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798015
{
Step s(m,0x798015,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x5u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798018
{
Step s(m,0x798018,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x9u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79801c
{
Step s(m,0x79801c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x6u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79801f
{
Step s(m,0x79801f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798023
{
Step s(m,0x798023,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x7u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798026
{
Step s(m,0x798026,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x17u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79802a
{
Step s(m,0x79802a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79802d
{
Step s(m,0x79802d,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x16u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798031
{
Step s(m,0x798031,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x9u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798034
{
Step s(m,0x798034,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x15u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798038
{
Step s(m,0x798038,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xau,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79803b
{
Step s(m,0x79803b,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79803f
{
Step s(m,0x79803f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xbu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798042
{
Step s(m,0x798042,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x13u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798046
{
Step s(m,0x798046,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798049
{
Step s(m,0x798049,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x12u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79804d
{
Step s(m,0x79804d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xdu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798050
{
Step s(m,0x798050,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x11u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798054
{
Step s(m,0x798054,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xeu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798057
{
Step s(m,0x798057,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79805b
{
Step s(m,0x79805b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xfu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79805e
{
Step s(m,0x79805e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1fu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798062
{
Step s(m,0x798062,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798065
{
Step s(m,0x798065,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1eu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798069
{
Step s(m,0x798069,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x11u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79806c
{
Step s(m,0x79806c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798070
{
Step s(m,0x798070,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x12u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798073
{
Step s(m,0x798073,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798077
{
Step s(m,0x798077,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x13u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79807a
{
Step s(m,0x79807a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1bu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79807e
{
Step s(m,0x79807e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798081
{
Step s(m,0x798081,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1au,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798085
{
Step s(m,0x798085,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x15u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798088
{
Step s(m,0x798088,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x19u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79808c
{
Step s(m,0x79808c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x16u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79808f
{
Step s(m,0x79808f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798093
{
Step s(m,0x798093,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x17u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798096
{
Step s(m,0x798096,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x27u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79809a
{
Step s(m,0x79809a,3);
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
// guest 0x79809d
{
Step s(m,0x79809d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980a0
{
Step s(m,0x7980a0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x26u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980a4
{
Step s(m,0x7980a4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x19u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980a7
{
Step s(m,0x7980a7,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x25u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980ab
{
Step s(m,0x7980ab,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1au,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980ae
{
Step s(m,0x7980ae,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980b2
{
Step s(m,0x7980b2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1bu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980b5
{
Step s(m,0x7980b5,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x23u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980b9
{
Step s(m,0x7980b9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980bc
{
Step s(m,0x7980bc,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x22u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980c0
{
Step s(m,0x7980c0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1du,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980c3
{
Step s(m,0x7980c3,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x21u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980c7
{
Step s(m,0x7980c7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1eu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980ca
{
Step s(m,0x7980ca,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980ce
{
Step s(m,0x7980ce,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980d1
{
Step s(m,0x7980d1,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2fu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980d5
{
Step s(m,0x7980d5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980d8
{
Step s(m,0x7980d8,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2eu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980dc
{
Step s(m,0x7980dc,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x21u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980df
{
Step s(m,0x7980df,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980e3
{
Step s(m,0x7980e3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x22u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980e6
{
Step s(m,0x7980e6,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980ea
{
Step s(m,0x7980ea,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x23u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980ed
{
Step s(m,0x7980ed,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2bu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980f1
{
Step s(m,0x7980f1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980f4
{
Step s(m,0x7980f4,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2au,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980f8
{
Step s(m,0x7980f8,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x25u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7980fb
{
Step s(m,0x7980fb,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x29u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7980ff
{
Step s(m,0x7980ff,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x26u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798102
{
Step s(m,0x798102,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798106
{
Step s(m,0x798106,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x27u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798109
{
Step s(m,0x798109,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x37u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79810d
{
Step s(m,0x79810d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798110
{
Step s(m,0x798110,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x36u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798114
{
Step s(m,0x798114,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x29u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798117
{
Step s(m,0x798117,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x35u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79811b
{
Step s(m,0x79811b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2au,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79811e
{
Step s(m,0x79811e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798122
{
Step s(m,0x798122,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2bu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798125
{
Step s(m,0x798125,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x33u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798129
{
Step s(m,0x798129,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79812c
{
Step s(m,0x79812c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x32u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798130
{
Step s(m,0x798130,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2du,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798133
{
Step s(m,0x798133,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x31u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798137
{
Step s(m,0x798137,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2eu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79813a
{
Step s(m,0x79813a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79813e
{
Step s(m,0x79813e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2fu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798141
{
Step s(m,0x798141,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3fu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798145
{
Step s(m,0x798145,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798148
{
Step s(m,0x798148,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3eu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79814c
{
Step s(m,0x79814c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x31u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79814f
{
Step s(m,0x79814f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798153
{
Step s(m,0x798153,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x32u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798156
{
Step s(m,0x798156,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79815a
{
Step s(m,0x79815a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x33u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79815d
{
Step s(m,0x79815d,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3bu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798161
{
Step s(m,0x798161,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798164
{
Step s(m,0x798164,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3au,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798168
{
Step s(m,0x798168,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x35u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79816b
{
Step s(m,0x79816b,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79816f
{
Step s(m,0x79816f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x36u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798172
{
Step s(m,0x798172,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x798176
{
Step s(m,0x798176,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x37u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798179
{
Step s(m,0x798179,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x47u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79817d
{
Step s(m,0x79817d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x38u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798180
{
Step s(m,0x798180,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x46u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798184
{
Step s(m,0x798184,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x39u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798187
{
Step s(m,0x798187,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x45u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79818b
{
Step s(m,0x79818b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3au,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79818e
{
Step s(m,0x79818e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x44u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x798192
{
Step s(m,0x798192,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3bu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x798195
{
Step s(m,0x798195,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x43u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x798199
{
Step s(m,0x798199,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79819c
{
Step s(m,0x79819c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x42u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x7981a0
{
Step s(m,0x7981a0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3du,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7981a3
{
Step s(m,0x7981a3,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x41u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x7981a7
{
Step s(m,0x7981a7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3eu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7981aa
{
Step s(m,0x7981aa,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x40u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x7981ae
{
Step s(m,0x7981ae,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3fu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7981b1
{
Step s(m,0x7981b1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7981b2
{
Step s(m,0x7981b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x7981b3
{
Step s(m,0x7981b3,1);
return s.ret(0);
}
}
Transfer fn_79a2c0(Machine& m,u32 pc){
switch(pc){
case 0x79a2c0:goto L79a2c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L79a2c0:
// guest 0x79a2c0
{
Step s(m,0x79a2c0,2);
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
// guest 0x79a2c2
{
Step s(m,0x79a2c2,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x70u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2c9
{
Step s(m,0x79a2c9,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=0x6a09e667u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2d0
{
Step s(m,0x79a2d0,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=0xbb67ae85u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2d7
{
Step s(m,0x79a2d7,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=0x3c6ef372u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2de
{
Step s(m,0x79a2de,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=0xa54ff53au;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2e5
{
Step s(m,0x79a2e5,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=0x510e527fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2ec
{
Step s(m,0x79a2ec,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=0x9b05688cu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2f3
{
Step s(m,0x79a2f3,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=0x1f83d9abu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a2fa
{
Step s(m,0x79a2fa,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=0x5be0cd19u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a301
{
Step s(m,0x79a301,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a304
{
Step s(m,0x79a304,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a307
{
Step s(m,0x79a307,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x74u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a30a
{
Step s(m,0x79a30a,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x78u,32);
[[maybe_unused]] const Word t1=0x20u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a311
{
Step s(m,0x79a311,1);
return s.ret(0);
}
}
Transfer fn_79a320(Machine& m,u32 pc){
switch(pc){
case 0x79a320:goto L79a320;
default: throw Fault{Stop::unknown_pc,pc};
}
L79a320:
// guest 0x79a320
{
Step s(m,0x79a320,2);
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
// guest 0x79a322
{
Step s(m,0x79a322,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x70u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a329
{
Step s(m,0x79a329,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=0xc1059ed8u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a330
{
Step s(m,0x79a330,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=0x367cd507u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a337
{
Step s(m,0x79a337,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=0x3070dd17u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a33e
{
Step s(m,0x79a33e,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=0xf70e5939u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a345
{
Step s(m,0x79a345,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=0xffc00b31u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a34c
{
Step s(m,0x79a34c,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=0x68581511u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a353
{
Step s(m,0x79a353,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=0x64f98fa7u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a35a
{
Step s(m,0x79a35a,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=0xbefa4fa4u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a361
{
Step s(m,0x79a361,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a364
{
Step s(m,0x79a364,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a367
{
Step s(m,0x79a367,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x74u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a36a
{
Step s(m,0x79a36a,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x78u,32);
[[maybe_unused]] const Word t1=0x1cu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a371
{
Step s(m,0x79a371,1);
return s.ret(0);
}
}
Transfer fn_79a440(Machine& m,u32 pc){
switch(pc){
case 0x79a440:goto L79a440;
case 0x79a47b:goto L79a47b;
case 0x79a482:goto L79a482;
case 0x79a48f:goto L79a48f;
case 0x79a4a8:goto L79a4a8;
case 0x79a4ec:goto L79a4ec;
default: throw Fault{Stop::unknown_pc,pc};
}
L79a440:
// guest 0x79a440
{
Step s(m,0x79a440,3);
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
// guest 0x79a443
{
Step s(m,0x79a443,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79a446
{
Step s(m,0x79a446,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a44a
{
Step s(m,0x79a44a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a44b
{
Step s(m,0x79a44b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x79a44e
{
Step s(m,0x79a44e,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x79a450
{
Step s(m,0x79a450,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x79a453
{
Step s(m,0x79a453,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x3fu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79a456
{
Step s(m,0x79a456,5);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x80u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x79a45b
{
Step s(m,0x79a45b,3);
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
// guest 0x79a45e
{
Step s(m,0x79a45e,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x38u,32));
s.set_flag(516,((t0^0x38u^(t0-0x38u))>>4)&1);
s.set_flag(523,sborrow(t0,0x38u,32));
[[maybe_unused]] const Word t3=sub(t0,0x38u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x79a461
{
Step s(m,0x79a461,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79a465
{
Step s(m,0x79a465,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x79a469
{
Step s(m,0x79a469,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L79a498;
}
// guest 0x79a46b
{
Step s(m,0x79a46b,5);
s.put(4,4,0x40u);
s.retire();
}
// guest 0x79a470
{
Step s(m,0x79a470,2);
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
// guest 0x79a472
{
Step s(m,0x79a472,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a473
{
Step s(m,0x79a473,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a475
{
Step s(m,0x79a475,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a476
{
Step s(m,0x79a476,5);
return s.call(0x79a440,0x695020,0x79a47b);
}
L79a47b:
// guest 0x79a47b
{
Step s(m,0x79a47b,2);
s.put(12,4,s.reg(24,4));
s.retire();
}
// guest 0x79a47d
{
Step s(m,0x79a47d,5);
return s.call(0x79a440,0x798670,0x79a482);
}
L79a482:
// guest 0x79a482
{
Step s(m,0x79a482,2);
[[maybe_unused]] const Word t0=0x38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a484
{
Step s(m,0x79a484,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x30u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x79a487
{
Step s(m,0x79a487,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a489
{
Step s(m,0x79a489,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a48a
{
Step s(m,0x79a48a,5);
return s.call(0x79a440,0x695020,0x79a48f);
}
L79a48f:
// guest 0x79a48f
{
Step s(m,0x79a48f,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x79a493
{
Step s(m,0x79a493,3);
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
// guest 0x79a496
{
Step s(m,0x79a496,2);
s.retire();
goto L79a4ab;
}
L79a498:
// guest 0x79a498
{
Step s(m,0x79a498,5);
s.put(4,4,0x38u);
s.retire();
}
// guest 0x79a49d
{
Step s(m,0x79a49d,2);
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
// guest 0x79a49f
{
Step s(m,0x79a49f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a4a0
{
Step s(m,0x79a4a0,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a4a2
{
Step s(m,0x79a4a2,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79a4a3
{
Step s(m,0x79a4a3,5);
return s.call(0x79a440,0x695020,0x79a4a8);
}
L79a4a8:
// guest 0x79a4a8
{
Step s(m,0x79a4a8,3);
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
L79a4ab:
// guest 0x79a4ab
{
Step s(m,0x79a4ab,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79a4af
{
Step s(m,0x79a4af,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x79a4b1
{
Step s(m,0x79a4b1,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x79a4b4
{
Step s(m,0x79a4b4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x68u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4b7
{
Step s(m,0x79a4b7,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x79a4b9
{
Step s(m,0x79a4b9,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x79a4bb
{
Step s(m,0x79a4bb,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x79a4be
{
Step s(m,0x79a4be,3);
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
// guest 0x79a4c1
{
Step s(m,0x79a4c1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x69u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4c4
{
Step s(m,0x79a4c4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6au,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4c7
{
Step s(m,0x79a4c7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6bu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4ca
{
Step s(m,0x79a4ca,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x79a4cc
{
Step s(m,0x79a4cc,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x79a4ce
{
Step s(m,0x79a4ce,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x79a4d0
{
Step s(m,0x79a4d0,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x79a4d3
{
Step s(m,0x79a4d3,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x79a4d6
{
Step s(m,0x79a4d6,3);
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
// guest 0x79a4d9
{
Step s(m,0x79a4d9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6fu,32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4dc
{
Step s(m,0x79a4dc,2);
s.put(12,4,s.reg(24,4));
s.retire();
}
// guest 0x79a4de
{
Step s(m,0x79a4de,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6cu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4e1
{
Step s(m,0x79a4e1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6du,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4e4
{
Step s(m,0x79a4e4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6eu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4e7
{
Step s(m,0x79a4e7,5);
return s.call(0x79a440,0x798670,0x79a4ec);
}
L79a4ec:
// guest 0x79a4ec
{
Step s(m,0x79a4ec,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xbu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a4f0
{
Step s(m,0x79a4f0,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(28,4),1,t0);
s.retire();
}
// guest 0x79a4f2
{
Step s(m,0x79a4f2,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xau,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a4f6
{
Step s(m,0x79a4f6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a4f9
{
Step s(m,0x79a4f9,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x9u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a4fd
{
Step s(m,0x79a4fd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a500
{
Step s(m,0x79a500,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a504
{
Step s(m,0x79a504,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a507
{
Step s(m,0x79a507,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a50b
{
Step s(m,0x79a50b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a50e
{
Step s(m,0x79a50e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xeu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a512
{
Step s(m,0x79a512,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x5u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a515
{
Step s(m,0x79a515,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xdu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a519
{
Step s(m,0x79a519,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x6u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a51c
{
Step s(m,0x79a51c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a520
{
Step s(m,0x79a520,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x7u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a523
{
Step s(m,0x79a523,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x13u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a527
{
Step s(m,0x79a527,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a52a
{
Step s(m,0x79a52a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x12u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a52e
{
Step s(m,0x79a52e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x9u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a531
{
Step s(m,0x79a531,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x11u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a535
{
Step s(m,0x79a535,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xau,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a538
{
Step s(m,0x79a538,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a53c
{
Step s(m,0x79a53c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xbu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a53f
{
Step s(m,0x79a53f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x17u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a543
{
Step s(m,0x79a543,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a546
{
Step s(m,0x79a546,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x16u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a54a
{
Step s(m,0x79a54a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xdu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a54d
{
Step s(m,0x79a54d,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x15u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a551
{
Step s(m,0x79a551,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xeu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a554
{
Step s(m,0x79a554,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a558
{
Step s(m,0x79a558,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xfu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a55b
{
Step s(m,0x79a55b,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1bu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a55f
{
Step s(m,0x79a55f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a562
{
Step s(m,0x79a562,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1au,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a566
{
Step s(m,0x79a566,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x11u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a569
{
Step s(m,0x79a569,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x19u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a56d
{
Step s(m,0x79a56d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x12u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a570
{
Step s(m,0x79a570,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a574
{
Step s(m,0x79a574,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x13u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a577
{
Step s(m,0x79a577,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1fu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a57b
{
Step s(m,0x79a57b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a57e
{
Step s(m,0x79a57e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1eu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a582
{
Step s(m,0x79a582,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x15u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a585
{
Step s(m,0x79a585,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a589
{
Step s(m,0x79a589,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x16u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a58c
{
Step s(m,0x79a58c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a590
{
Step s(m,0x79a590,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x17u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a593
{
Step s(m,0x79a593,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x23u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a597
{
Step s(m,0x79a597,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a59a
{
Step s(m,0x79a59a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x22u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a59e
{
Step s(m,0x79a59e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x19u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5a1
{
Step s(m,0x79a5a1,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x21u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5a5
{
Step s(m,0x79a5a5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1au,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5a8
{
Step s(m,0x79a5a8,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5ac
{
Step s(m,0x79a5ac,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1bu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5af
{
Step s(m,0x79a5af,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x27u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5b3
{
Step s(m,0x79a5b3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5b6
{
Step s(m,0x79a5b6,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x26u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5ba
{
Step s(m,0x79a5ba,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1du,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5bd
{
Step s(m,0x79a5bd,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x25u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5c1
{
Step s(m,0x79a5c1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1eu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5c4
{
Step s(m,0x79a5c4,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79a5c8
{
Step s(m,0x79a5c8,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79a5cb
{
Step s(m,0x79a5cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x79a5cc
{
Step s(m,0x79a5cc,3);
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
// guest 0x79a5cf
{
Step s(m,0x79a5cf,1);
return s.ret(0);
}
}
Transfer fn_79b840(Machine& m,u32 pc){
switch(pc){
case 0x79b840:goto L79b840;
case 0x79b87b:goto L79b87b;
case 0x79b882:goto L79b882;
case 0x79b88f:goto L79b88f;
case 0x79b8a8:goto L79b8a8;
case 0x79b8ec:goto L79b8ec;
default: throw Fault{Stop::unknown_pc,pc};
}
L79b840:
// guest 0x79b840
{
Step s(m,0x79b840,3);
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
// guest 0x79b843
{
Step s(m,0x79b843,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79b846
{
Step s(m,0x79b846,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79b84a
{
Step s(m,0x79b84a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b84b
{
Step s(m,0x79b84b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x79b84e
{
Step s(m,0x79b84e,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x79b850
{
Step s(m,0x79b850,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x79b853
{
Step s(m,0x79b853,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x3fu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79b856
{
Step s(m,0x79b856,5);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x80u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x79b85b
{
Step s(m,0x79b85b,3);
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
// guest 0x79b85e
{
Step s(m,0x79b85e,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x38u,32));
s.set_flag(516,((t0^0x38u^(t0-0x38u))>>4)&1);
s.set_flag(523,sborrow(t0,0x38u,32));
[[maybe_unused]] const Word t3=sub(t0,0x38u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x79b861
{
Step s(m,0x79b861,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79b865
{
Step s(m,0x79b865,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x79b869
{
Step s(m,0x79b869,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L79b898;
}
// guest 0x79b86b
{
Step s(m,0x79b86b,5);
s.put(4,4,0x40u);
s.retire();
}
// guest 0x79b870
{
Step s(m,0x79b870,2);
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
// guest 0x79b872
{
Step s(m,0x79b872,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b873
{
Step s(m,0x79b873,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b875
{
Step s(m,0x79b875,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b876
{
Step s(m,0x79b876,5);
return s.call(0x79b840,0x695020,0x79b87b);
}
L79b87b:
// guest 0x79b87b
{
Step s(m,0x79b87b,2);
s.put(12,4,s.reg(24,4));
s.retire();
}
// guest 0x79b87d
{
Step s(m,0x79b87d,5);
return s.call(0x79b840,0x79aa30,0x79b882);
}
L79b882:
// guest 0x79b882
{
Step s(m,0x79b882,2);
[[maybe_unused]] const Word t0=0x38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b884
{
Step s(m,0x79b884,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x79b887
{
Step s(m,0x79b887,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b889
{
Step s(m,0x79b889,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b88a
{
Step s(m,0x79b88a,5);
return s.call(0x79b840,0x695020,0x79b88f);
}
L79b88f:
// guest 0x79b88f
{
Step s(m,0x79b88f,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x79b893
{
Step s(m,0x79b893,3);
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
// guest 0x79b896
{
Step s(m,0x79b896,2);
s.retire();
goto L79b8ab;
}
L79b898:
// guest 0x79b898
{
Step s(m,0x79b898,5);
s.put(4,4,0x38u);
s.retire();
}
// guest 0x79b89d
{
Step s(m,0x79b89d,2);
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
// guest 0x79b89f
{
Step s(m,0x79b89f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b8a0
{
Step s(m,0x79b8a0,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b8a2
{
Step s(m,0x79b8a2,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79b8a3
{
Step s(m,0x79b8a3,5);
return s.call(0x79b840,0x695020,0x79b8a8);
}
L79b8a8:
// guest 0x79b8a8
{
Step s(m,0x79b8a8,3);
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
L79b8ab:
// guest 0x79b8ab
{
Step s(m,0x79b8ab,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79b8af
{
Step s(m,0x79b8af,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x79b8b1
{
Step s(m,0x79b8b1,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x79b8b4
{
Step s(m,0x79b8b4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5cu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8b7
{
Step s(m,0x79b8b7,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x79b8b9
{
Step s(m,0x79b8b9,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x79b8bb
{
Step s(m,0x79b8bb,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x79b8be
{
Step s(m,0x79b8be,3);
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
// guest 0x79b8c1
{
Step s(m,0x79b8c1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5du,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8c4
{
Step s(m,0x79b8c4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5eu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8c7
{
Step s(m,0x79b8c7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5fu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8ca
{
Step s(m,0x79b8ca,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x79b8cc
{
Step s(m,0x79b8cc,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x79b8ce
{
Step s(m,0x79b8ce,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x79b8d0
{
Step s(m,0x79b8d0,3);
[[maybe_unused]] const Word t0=bit_and(0x18u,0x1fu,32);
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
// guest 0x79b8d3
{
Step s(m,0x79b8d3,3);
[[maybe_unused]] const Word t0=bit_and(0x10u,0x1fu,32);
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
// guest 0x79b8d6
{
Step s(m,0x79b8d6,3);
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
// guest 0x79b8d9
{
Step s(m,0x79b8d9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x63u,32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8dc
{
Step s(m,0x79b8dc,2);
s.put(12,4,s.reg(24,4));
s.retire();
}
// guest 0x79b8de
{
Step s(m,0x79b8de,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x60u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8e1
{
Step s(m,0x79b8e1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x61u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8e4
{
Step s(m,0x79b8e4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x62u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8e7
{
Step s(m,0x79b8e7,5);
return s.call(0x79b840,0x79aa30,0x79b8ec);
}
L79b8ec:
// guest 0x79b8ec
{
Step s(m,0x79b8ec,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xbu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b8f0
{
Step s(m,0x79b8f0,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(28,4),1,t0);
s.retire();
}
// guest 0x79b8f2
{
Step s(m,0x79b8f2,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xau,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b8f6
{
Step s(m,0x79b8f6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b8f9
{
Step s(m,0x79b8f9,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x9u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b8fd
{
Step s(m,0x79b8fd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b900
{
Step s(m,0x79b900,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b904
{
Step s(m,0x79b904,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b907
{
Step s(m,0x79b907,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b90b
{
Step s(m,0x79b90b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b90e
{
Step s(m,0x79b90e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xeu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b912
{
Step s(m,0x79b912,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x5u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b915
{
Step s(m,0x79b915,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xdu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b919
{
Step s(m,0x79b919,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x6u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b91c
{
Step s(m,0x79b91c,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b920
{
Step s(m,0x79b920,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x7u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b923
{
Step s(m,0x79b923,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x13u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b927
{
Step s(m,0x79b927,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b92a
{
Step s(m,0x79b92a,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x12u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b92e
{
Step s(m,0x79b92e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x9u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b931
{
Step s(m,0x79b931,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x11u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b935
{
Step s(m,0x79b935,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xau,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b938
{
Step s(m,0x79b938,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b93c
{
Step s(m,0x79b93c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xbu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b93f
{
Step s(m,0x79b93f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x17u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b943
{
Step s(m,0x79b943,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b946
{
Step s(m,0x79b946,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x16u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b94a
{
Step s(m,0x79b94a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xdu,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b94d
{
Step s(m,0x79b94d,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x15u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b951
{
Step s(m,0x79b951,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xeu,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b954
{
Step s(m,0x79b954,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b958
{
Step s(m,0x79b958,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xfu,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b95b
{
Step s(m,0x79b95b,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1bu,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b95f
{
Step s(m,0x79b95f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b962
{
Step s(m,0x79b962,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1au,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b966
{
Step s(m,0x79b966,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x11u,32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b969
{
Step s(m,0x79b969,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x19u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b96d
{
Step s(m,0x79b96d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x12u,32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b970
{
Step s(m,0x79b970,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x79b974
{
Step s(m,0x79b974,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x13u,32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x79b977
{
Step s(m,0x79b977,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x79b978
{
Step s(m,0x79b978,3);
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
// guest 0x79b97b
{
Step s(m,0x79b97b,1);
return s.ret(0);
}
}
Transfer fn_79daf0(Machine& m,u32 pc){
switch(pc){
case 0x79daf0:goto L79daf0;
case 0x79db14:goto L79db14;
case 0x79db34:goto L79db34;
default: throw Fault{Stop::unknown_pc,pc};
}
L79daf0:
// guest 0x79daf0
{
Step s(m,0x79daf0,3);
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
// guest 0x79daf3
{
Step s(m,0x79daf3,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x79daf6
{
Step s(m,0x79daf6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79daf7
{
Step s(m,0x79daf7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79dafb
{
Step s(m,0x79dafb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x79daff
{
Step s(m,0x79daff,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db00
{
Step s(m,0x79db00,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79db04
{
Step s(m,0x79db04,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db05
{
Step s(m,0x79db05,2);
[[maybe_unused]] const Word t0=0x3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db07
{
Step s(m,0x79db07,2);
[[maybe_unused]] const Word t0=0x3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db09
{
Step s(m,0x79db09,5);
[[maybe_unused]] const Word t0=0x986130u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db0e
{
Step s(m,0x79db0e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db0f
{
Step s(m,0x79db0f,5);
return s.call(0x79daf0,0x6e5ad0,0x79db14);
}
L79db14:
// guest 0x79db14
{
Step s(m,0x79db14,3);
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
// guest 0x79db17
{
Step s(m,0x79db17,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79db19
{
Step s(m,0x79db19,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79db21;
}
L79db1b:
// guest 0x79db1b
{
Step s(m,0x79db1b,2);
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
// guest 0x79db1d
{
Step s(m,0x79db1d,3);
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
// guest 0x79db20
{
Step s(m,0x79db20,1);
return s.ret(0);
}
L79db21:
// guest 0x79db21
{
Step s(m,0x79db21,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x79db24
{
Step s(m,0x79db24,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x79db28
{
Step s(m,0x79db28,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79db2c
{
Step s(m,0x79db2c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db2d
{
Step s(m,0x79db2d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db2e
{
Step s(m,0x79db2e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79db2f
{
Step s(m,0x79db2f,5);
return s.call(0x79daf0,0x704300,0x79db34);
}
L79db34:
// guest 0x79db34
{
Step s(m,0x79db34,3);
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
// guest 0x79db37
{
Step s(m,0x79db37,3);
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
// guest 0x79db3a
{
Step s(m,0x79db3a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79db1b;
}
// guest 0x79db3c
{
Step s(m,0x79db3c,7);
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
// guest 0x79db43
{
Step s(m,0x79db43,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x79db48
{
Step s(m,0x79db48,3);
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
// guest 0x79db4b
{
Step s(m,0x79db4b,1);
return s.ret(0);
}
}
Transfer fn_79de80(Machine& m,u32 pc){
switch(pc){
case 0x79de80:goto L79de80;
case 0x79dea0:goto L79dea0;
case 0x79debe:goto L79debe;
default: throw Fault{Stop::unknown_pc,pc};
}
L79de80:
// guest 0x79de80
{
Step s(m,0x79de80,3);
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
// guest 0x79de83
{
Step s(m,0x79de83,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x79de86
{
Step s(m,0x79de86,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79de87
{
Step s(m,0x79de87,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79de8b
{
Step s(m,0x79de8b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x79de8f
{
Step s(m,0x79de8f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79de90
{
Step s(m,0x79de90,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79de94
{
Step s(m,0x79de94,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79de95
{
Step s(m,0x79de95,5);
[[maybe_unused]] const Word t0=0x98616cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79de9a
{
Step s(m,0x79de9a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79de9b
{
Step s(m,0x79de9b,5);
return s.call(0x79de80,0x6e7c80,0x79dea0);
}
L79dea0:
// guest 0x79dea0
{
Step s(m,0x79dea0,3);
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
// guest 0x79dea3
{
Step s(m,0x79dea3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79dea5
{
Step s(m,0x79dea5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79deab;
}
// guest 0x79dea7
{
Step s(m,0x79dea7,3);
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
// guest 0x79deaa
{
Step s(m,0x79deaa,1);
return s.ret(0);
}
L79deab:
// guest 0x79deab
{
Step s(m,0x79deab,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x79deae
{
Step s(m,0x79deae,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x79deb2
{
Step s(m,0x79deb2,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79deb6
{
Step s(m,0x79deb6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79deb7
{
Step s(m,0x79deb7,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79deb8
{
Step s(m,0x79deb8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79deb9
{
Step s(m,0x79deb9,5);
return s.call(0x79de80,0x703210,0x79debe);
}
L79debe:
// guest 0x79debe
{
Step s(m,0x79debe,3);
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
// guest 0x79dec1
{
Step s(m,0x79dec1,3);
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
// guest 0x79dec4
{
Step s(m,0x79dec4,1);
return s.ret(0);
}
}
Transfer fn_79ded0(Machine& m,u32 pc){
switch(pc){
case 0x79ded0:goto L79ded0;
case 0x79def5:goto L79def5;
case 0x79df1a:goto L79df1a;
default: throw Fault{Stop::unknown_pc,pc};
}
L79ded0:
// guest 0x79ded0
{
Step s(m,0x79ded0,3);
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
// guest 0x79ded3
{
Step s(m,0x79ded3,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x79ded6
{
Step s(m,0x79ded6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79ded7
{
Step s(m,0x79ded7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x79dedb
{
Step s(m,0x79dedb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79dedc
{
Step s(m,0x79dedc,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x79dee0
{
Step s(m,0x79dee0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79dee4
{
Step s(m,0x79dee4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79dee5
{
Step s(m,0x79dee5,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x79dee9
{
Step s(m,0x79dee9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79deea
{
Step s(m,0x79deea,5);
[[maybe_unused]] const Word t0=0x98617cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79deef
{
Step s(m,0x79deef,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79def0
{
Step s(m,0x79def0,5);
return s.call(0x79ded0,0x6e7c80,0x79def5);
}
L79def5:
// guest 0x79def5
{
Step s(m,0x79def5,3);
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
// guest 0x79def8
{
Step s(m,0x79def8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79defa
{
Step s(m,0x79defa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79df02;
}
L79defc:
// guest 0x79defc
{
Step s(m,0x79defc,2);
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
// guest 0x79defe
{
Step s(m,0x79defe,3);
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
// guest 0x79df01
{
Step s(m,0x79df01,1);
return s.ret(0);
}
L79df02:
// guest 0x79df02
{
Step s(m,0x79df02,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x79df05
{
Step s(m,0x79df05,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79df09
{
Step s(m,0x79df09,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x79df0d
{
Step s(m,0x79df0d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df0e
{
Step s(m,0x79df0e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x79df12
{
Step s(m,0x79df12,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df13
{
Step s(m,0x79df13,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df14
{
Step s(m,0x79df14,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df15
{
Step s(m,0x79df15,5);
return s.call(0x79ded0,0x703420,0x79df1a);
}
L79df1a:
// guest 0x79df1a
{
Step s(m,0x79df1a,3);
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
// guest 0x79df1d
{
Step s(m,0x79df1d,3);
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
// guest 0x79df20
{
Step s(m,0x79df20,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79defc;
}
// guest 0x79df22
{
Step s(m,0x79df22,7);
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
// guest 0x79df29
{
Step s(m,0x79df29,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x79df2e
{
Step s(m,0x79df2e,3);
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
// guest 0x79df31
{
Step s(m,0x79df31,1);
return s.ret(0);
}
}
Transfer fn_79df40(Machine& m,u32 pc){
switch(pc){
case 0x79df40:goto L79df40;
case 0x79df60:goto L79df60;
case 0x79df80:goto L79df80;
default: throw Fault{Stop::unknown_pc,pc};
}
L79df40:
// guest 0x79df40
{
Step s(m,0x79df40,3);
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
// guest 0x79df43
{
Step s(m,0x79df43,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x79df46
{
Step s(m,0x79df46,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df47
{
Step s(m,0x79df47,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79df4b
{
Step s(m,0x79df4b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x79df4f
{
Step s(m,0x79df4f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df50
{
Step s(m,0x79df50,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x79df54
{
Step s(m,0x79df54,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df55
{
Step s(m,0x79df55,5);
[[maybe_unused]] const Word t0=0x98618cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df5a
{
Step s(m,0x79df5a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df5b
{
Step s(m,0x79df5b,5);
return s.call(0x79df40,0x6e7c80,0x79df60);
}
L79df60:
// guest 0x79df60
{
Step s(m,0x79df60,3);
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
// guest 0x79df63
{
Step s(m,0x79df63,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x79df65
{
Step s(m,0x79df65,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L79df6d;
}
L79df67:
// guest 0x79df67
{
Step s(m,0x79df67,2);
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
// guest 0x79df69
{
Step s(m,0x79df69,3);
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
// guest 0x79df6c
{
Step s(m,0x79df6c,1);
return s.ret(0);
}
L79df6d:
// guest 0x79df6d
{
Step s(m,0x79df6d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x79df70
{
Step s(m,0x79df70,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x79df74
{
Step s(m,0x79df74,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79df78
{
Step s(m,0x79df78,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df79
{
Step s(m,0x79df79,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df7a
{
Step s(m,0x79df7a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79df7b
{
Step s(m,0x79df7b,5);
return s.call(0x79df40,0x703520,0x79df80);
}
L79df80:
// guest 0x79df80
{
Step s(m,0x79df80,3);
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
// guest 0x79df83
{
Step s(m,0x79df83,3);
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
// guest 0x79df86
{
Step s(m,0x79df86,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L79df67;
}
// guest 0x79df88
{
Step s(m,0x79df88,7);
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
// guest 0x79df8f
{
Step s(m,0x79df8f,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x79df94
{
Step s(m,0x79df94,3);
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
// guest 0x79df97
{
Step s(m,0x79df97,1);
return s.ret(0);
}
}
Transfer fn_79e7b0(Machine& m,u32 pc){
switch(pc){
case 0x79e7b0:goto L79e7b0;
case 0x79e7c7:goto L79e7c7;
default: throw Fault{Stop::unknown_pc,pc};
}
L79e7b0:
// guest 0x79e7b0
{
Step s(m,0x79e7b0,3);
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
// guest 0x79e7b3
{
Step s(m,0x79e7b3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x79e7b5
{
Step s(m,0x79e7b5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x79e7b8
{
Step s(m,0x79e7b8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79e7b9
{
Step s(m,0x79e7b9,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79e7bb
{
Step s(m,0x79e7bb,5);
[[maybe_unused]] const Word t0=0x989680u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79e7c0
{
Step s(m,0x79e7c0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79e7c1
{
Step s(m,0x79e7c1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x79e7c2
{
Step s(m,0x79e7c2,5);
return s.call(0x79e7b0,0x82ac40,0x79e7c7);
}
L79e7c7:
// guest 0x79e7c7
{
Step s(m,0x79e7c7,3);
[[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t1=sext(0x64u,32,64);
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
// guest 0x79e7ca
{
Step s(m,0x79e7ca,6);
s.set_flag(512,less(s.reg(0,4),s.load(0xa4b6d8u,4),32));
s.set_flag(516,((s.reg(0,4)^s.load(0xa4b6d8u,4)^(s.reg(0,4)-s.load(0xa4b6d8u,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.load(0xa4b6d8u,4),32));
s.put(0,4,sub(s.reg(0,4),s.load(0xa4b6d8u,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x79e7d0
{
Step s(m,0x79e7d0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79e7d4
{
Step s(m,0x79e7d4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x79e7d8
{
Step s(m,0x79e7d8,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x79e7dc
{
Step s(m,0x79e7dc,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x79e7de
{
Step s(m,0x79e7de,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x79e7e2
{
Step s(m,0x79e7e2,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x79e7e4
{
Step s(m,0x79e7e4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x79e7e5
{
Step s(m,0x79e7e5,3);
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
// guest 0x79e7e8
{
Step s(m,0x79e7e8,1);
return s.ret(0);
}
}
}
