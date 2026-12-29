#include "machine.hpp"
namespace pcode::integer {
Transfer fn_6e0410(Machine& m,u32 pc){
switch(pc){
case 0x6e0410:goto L6e0410;
case 0x6e042e:goto L6e042e;
case 0x6e0445:goto L6e0445;
case 0x6e0459:goto L6e0459;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e0410:
// guest 0x6e0410
{
Step s(m,0x6e0410,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0411
{
Step s(m,0x6e0411,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e0415
{
Step s(m,0x6e0415,2);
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
// guest 0x6e0417
{
Step s(m,0x6e0417,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e044a;
}
// guest 0x6e0419
{
Step s(m,0x6e0419,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e041c
{
Step s(m,0x6e041c,5);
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
// guest 0x6e0421
{
Step s(m,0x6e0421,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e0435;
}
// guest 0x6e0423
{
Step s(m,0x6e0423,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0428
{
Step s(m,0x6e0428,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0429
{
Step s(m,0x6e0429,5);
return s.call(0x6e0410,0x6d5670,0x6e042e);
}
L6e042e:
// guest 0x6e042e
{
Step s(m,0x6e042e,3);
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
// guest 0x6e0431
{
Step s(m,0x6e0431,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e0433
{
Step s(m,0x6e0433,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e044a;
}
L6e0435:
// guest 0x6e0435
{
Step s(m,0x6e0435,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e0439
{
Step s(m,0x6e0439,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e043d
{
Step s(m,0x6e043d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e043e
{
Step s(m,0x6e043e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e043f
{
Step s(m,0x6e043f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0440
{
Step s(m,0x6e0440,5);
return s.call(0x6e0410,0x6e0390,0x6e0445);
}
L6e0445:
// guest 0x6e0445
{
Step s(m,0x6e0445,3);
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
// guest 0x6e0448
{
Step s(m,0x6e0448,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e0449
{
Step s(m,0x6e0449,1);
return s.ret(0);
}
L6e044a:
// guest 0x6e044a
{
Step s(m,0x6e044a,5);
[[maybe_unused]] const Word t0=0x163u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e044f
{
Step s(m,0x6e044f,5);
[[maybe_unused]] const Word t0=0x8d1e94u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0454
{
Step s(m,0x6e0454,5);
return s.call(0x6e0410,0x6e1dc0,0x6e0459);
}
L6e0459:
// guest 0x6e0459
{
Step s(m,0x6e0459,3);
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
// guest 0x6e045c
{
Step s(m,0x6e045c,2);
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
// guest 0x6e045e
{
Step s(m,0x6e045e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e045f
{
Step s(m,0x6e045f,1);
return s.ret(0);
}
}
Transfer fn_6e0fc0(Machine& m,u32 pc){
switch(pc){
case 0x6e0fc0:goto L6e0fc0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e0fc0:
// guest 0x6e0fc0
{
Step s(m,0x6e0fc0,5);
s.put(0,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6e0fc5
{
Step s(m,0x6e0fc5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e0fc8
{
Step s(m,0x6e0fc8,1);
return s.ret(0);
}
}
Transfer fn_6e0fd0(Machine& m,u32 pc){
switch(pc){
case 0x6e0fd0:goto L6e0fd0;
case 0x6e1003:goto L6e1003;
case 0x6e1025:goto L6e1025;
case 0x6e1059:goto L6e1059;
case 0x6e106d:goto L6e106d;
case 0x6e1090:goto L6e1090;
case 0x6e10a3:goto L6e10a3;
case 0x6e10bb:goto L6e10bb;
case 0x6e10c9:goto L6e10c9;
case 0x6e10e0:goto L6e10e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e0fd0:
// guest 0x6e0fd0
{
Step s(m,0x6e0fd0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0fd1
{
Step s(m,0x6e0fd1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6e0fd5
{
Step s(m,0x6e0fd5,2);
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
// guest 0x6e0fd7
{
Step s(m,0x6e0fd7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0fd8
{
Step s(m,0x6e0fd8,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1102;
}
// guest 0x6e0fde
{
Step s(m,0x6e0fde,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e0fe2
{
Step s(m,0x6e0fe2,2);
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
// guest 0x6e0fe4
{
Step s(m,0x6e0fe4,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1102;
}
// guest 0x6e0fea
{
Step s(m,0x6e0fea,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e0fed
{
Step s(m,0x6e0fed,5);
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
// guest 0x6e0ff2
{
Step s(m,0x6e0ff2,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e10c1;
}
// guest 0x6e0ff8
{
Step s(m,0x6e0ff8,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0ffd
{
Step s(m,0x6e0ffd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e0ffe
{
Step s(m,0x6e0ffe,5);
return s.call(0x6e0fd0,0x6d5670,0x6e1003);
}
L6e1003:
// guest 0x6e1003
{
Step s(m,0x6e1003,3);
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
// guest 0x6e1006
{
Step s(m,0x6e1006,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e1008
{
Step s(m,0x6e1008,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e10c1;
}
// guest 0x6e100e
{
Step s(m,0x6e100e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e1011
{
Step s(m,0x6e1011,5);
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
// guest 0x6e1016
{
Step s(m,0x6e1016,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e102c;
}
// guest 0x6e1018
{
Step s(m,0x6e1018,6);
s.put(4,4,s.load(0xa169f0u,4));
s.retire();
}
// guest 0x6e101e
{
Step s(m,0x6e101e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e101f
{
Step s(m,0x6e101f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1020
{
Step s(m,0x6e1020,5);
return s.call(0x6e0fd0,0x6d5670,0x6e1025);
}
L6e1025:
// guest 0x6e1025
{
Step s(m,0x6e1025,3);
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
// guest 0x6e1028
{
Step s(m,0x6e1028,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e102a
{
Step s(m,0x6e102a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e103d;
}
L6e102c:
// guest 0x6e102c
{
Step s(m,0x6e102c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e102f
{
Step s(m,0x6e102f,5);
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
// guest 0x6e1034
{
Step s(m,0x6e1034,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e103b;
}
// guest 0x6e1036
{
Step s(m,0x6e1036,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6e1039
{
Step s(m,0x6e1039,2);
s.retire();
goto L6e103d;
}
L6e103b:
// guest 0x6e103b
{
Step s(m,0x6e103b,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
L6e103d:
// guest 0x6e103d
{
Step s(m,0x6e103d,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e1040
{
Step s(m,0x6e1040,5);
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
// guest 0x6e1045
{
Step s(m,0x6e1045,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1074;
}
// guest 0x6e1047
{
Step s(m,0x6e1047,5);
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
// guest 0x6e104c
{
Step s(m,0x6e104c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1060;
}
// guest 0x6e104e
{
Step s(m,0x6e104e,5);
[[maybe_unused]] const Word t0=0xa15380u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1053
{
Step s(m,0x6e1053,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1054
{
Step s(m,0x6e1054,5);
return s.call(0x6e0fd0,0x6d5670,0x6e1059);
}
L6e1059:
// guest 0x6e1059
{
Step s(m,0x6e1059,3);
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
// guest 0x6e105c
{
Step s(m,0x6e105c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e105e
{
Step s(m,0x6e105e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e10aa;
}
L6e1060:
// guest 0x6e1060
{
Step s(m,0x6e1060,6);
s.put(8,4,s.load(0xa169f0u,4));
s.retire();
}
// guest 0x6e1066
{
Step s(m,0x6e1066,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1067
{
Step s(m,0x6e1067,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1068
{
Step s(m,0x6e1068,5);
return s.call(0x6e0fd0,0x6d5670,0x6e106d);
}
L6e106d:
// guest 0x6e106d
{
Step s(m,0x6e106d,3);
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
// guest 0x6e1070
{
Step s(m,0x6e1070,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e1072
{
Step s(m,0x6e1072,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e10aa;
}
L6e1074:
// guest 0x6e1074
{
Step s(m,0x6e1074,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e1077
{
Step s(m,0x6e1077,5);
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
// guest 0x6e107c
{
Step s(m,0x6e107c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e10b4;
}
// guest 0x6e107e
{
Step s(m,0x6e107e,5);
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
// guest 0x6e1083
{
Step s(m,0x6e1083,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1097;
}
// guest 0x6e1085
{
Step s(m,0x6e1085,5);
[[maybe_unused]] const Word t0=0xa15380u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e108a
{
Step s(m,0x6e108a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e108b
{
Step s(m,0x6e108b,5);
return s.call(0x6e0fd0,0x6d5670,0x6e1090);
}
L6e1090:
// guest 0x6e1090
{
Step s(m,0x6e1090,3);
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
// guest 0x6e1093
{
Step s(m,0x6e1093,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e1095
{
Step s(m,0x6e1095,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e10aa;
}
L6e1097:
// guest 0x6e1097
{
Step s(m,0x6e1097,5);
s.put(0,4,s.load(0xa169f0u,4));
s.retire();
}
// guest 0x6e109c
{
Step s(m,0x6e109c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e109d
{
Step s(m,0x6e109d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e109e
{
Step s(m,0x6e109e,5);
return s.call(0x6e0fd0,0x6d5670,0x6e10a3);
}
L6e10a3:
// guest 0x6e10a3
{
Step s(m,0x6e10a3,3);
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
// guest 0x6e10a6
{
Step s(m,0x6e10a6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e10a8
{
Step s(m,0x6e10a8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e10b4;
}
L6e10aa:
// guest 0x6e10aa
{
Step s(m,0x6e10aa,2);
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
// guest 0x6e10ac
{
Step s(m,0x6e10ac,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(20,4),t0,32));
s.set_flag(516,((s.reg(20,4)^t0^(s.reg(20,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(20,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6e10ae
{
Step s(m,0x6e10ae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e10af
{
Step s(m,0x6e10af,3);
s.put(0,1,s.flag(518));
s.retire();
}
// guest 0x6e10b2
{
Step s(m,0x6e10b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e10b3
{
Step s(m,0x6e10b3,1);
return s.ret(0);
}
L6e10b4:
// guest 0x6e10b4
{
Step s(m,0x6e10b4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10b5
{
Step s(m,0x6e10b5,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10b6
{
Step s(m,0x6e10b6,5);
return s.call(0x6e0fd0,0x704020,0x6e10bb);
}
L6e10bb:
// guest 0x6e10bb
{
Step s(m,0x6e10bb,3);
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
// guest 0x6e10be
{
Step s(m,0x6e10be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e10bf
{
Step s(m,0x6e10bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e10c0
{
Step s(m,0x6e10c0,1);
return s.ret(0);
}
L6e10c1:
// guest 0x6e10c1
{
Step s(m,0x6e10c1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10c2
{
Step s(m,0x6e10c2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10c3
{
Step s(m,0x6e10c3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10c4
{
Step s(m,0x6e10c4,5);
return s.call(0x6e0fd0,0x6dfe20,0x6e10c9);
}
L6e10c9:
// guest 0x6e10c9
{
Step s(m,0x6e10c9,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x6e10cb
{
Step s(m,0x6e10cb,3);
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
// guest 0x6e10ce
{
Step s(m,0x6e10ce,2);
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
// guest 0x6e10d0
{
Step s(m,0x6e10d0,2);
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
// guest 0x6e10d2
{
Step s(m,0x6e10d2,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6e10f1;
}
// guest 0x6e10d4
{
Step s(m,0x6e10d4,3);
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
L6e10d7:
// guest 0x6e10d7
{
Step s(m,0x6e10d7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e10d9
{
Step s(m,0x6e10d9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10da
{
Step s(m,0x6e10da,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e10db
{
Step s(m,0x6e10db,5);
return s.call(0x6e0fd0,0x6e0fd0,0x6e10e0);
}
L6e10e0:
// guest 0x6e10e0
{
Step s(m,0x6e10e0,3);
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
// guest 0x6e10e3
{
Step s(m,0x6e10e3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e10e5
{
Step s(m,0x6e10e5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e10f8;
}
// guest 0x6e10e7
{
Step s(m,0x6e10e7,3);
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
// guest 0x6e10ea
{
Step s(m,0x6e10ea,3);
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
// guest 0x6e10ed
{
Step s(m,0x6e10ed,2);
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
// guest 0x6e10ef
{
Step s(m,0x6e10ef,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e10d7;
}
L6e10f1:
// guest 0x6e10f1
{
Step s(m,0x6e10f1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e10f2
{
Step s(m,0x6e10f2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e10f3
{
Step s(m,0x6e10f3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e10f4
{
Step s(m,0x6e10f4,2);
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
// guest 0x6e10f6
{
Step s(m,0x6e10f6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e10f7
{
Step s(m,0x6e10f7,1);
return s.ret(0);
}
L6e10f8:
// guest 0x6e10f8
{
Step s(m,0x6e10f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e10f9
{
Step s(m,0x6e10f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e10fa
{
Step s(m,0x6e10fa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e10fb
{
Step s(m,0x6e10fb,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6e1100
{
Step s(m,0x6e1100,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e1101
{
Step s(m,0x6e1101,1);
return s.ret(0);
}
L6e1102:
// guest 0x6e1102
{
Step s(m,0x6e1102,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e1103
{
Step s(m,0x6e1103,2);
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
// guest 0x6e1105
{
Step s(m,0x6e1105,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e1106
{
Step s(m,0x6e1106,1);
return s.ret(0);
}
}
Transfer fn_6e1110(Machine& m,u32 pc){
switch(pc){
case 0x6e1110:goto L6e1110;
case 0x6e1123:goto L6e1123;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e1110:
// guest 0x6e1110
{
Step s(m,0x6e1110,5);
s.put(0,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6e1115
{
Step s(m,0x6e1115,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e1119
{
Step s(m,0x6e1119,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e111c
{
Step s(m,0x6e111c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e111d
{
Step s(m,0x6e111d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e111e
{
Step s(m,0x6e111e,5);
return s.call(0x6e1110,0x6e0fd0,0x6e1123);
}
L6e1123:
// guest 0x6e1123
{
Step s(m,0x6e1123,3);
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
// guest 0x6e1126
{
Step s(m,0x6e1126,1);
return s.ret(0);
}
}
Transfer fn_6e1130(Machine& m,u32 pc){
switch(pc){
case 0x6e1130:goto L6e1130;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e1130:
// guest 0x6e1130
{
Step s(m,0x6e1130,5);
s.put(0,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6e1135
{
Step s(m,0x6e1135,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e1138
{
Step s(m,0x6e1138,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e113c
{
Step s(m,0x6e113c,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x6e113e
{
Step s(m,0x6e113e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e1141
{
Step s(m,0x6e1141,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e1145
{
Step s(m,0x6e1145,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x6e1147
{
Step s(m,0x6e1147,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e114a
{
Step s(m,0x6e114a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e114e
{
Step s(m,0x6e114e,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x6e1150
{
Step s(m,0x6e1150,2);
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
// guest 0x6e1152
{
Step s(m,0x6e1152,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e1155
{
Step s(m,0x6e1155,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e1158
{
Step s(m,0x6e1158,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e115b
{
Step s(m,0x6e115b,1);
return s.ret(0);
}
}
Transfer fn_6e1210(Machine& m,u32 pc){
switch(pc){
case 0x6e1210:goto L6e1210;
case 0x6e1225:goto L6e1225;
case 0x6e1242:goto L6e1242;
case 0x6e1253:goto L6e1253;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e1210:
// guest 0x6e1210
{
Step s(m,0x6e1210,5);
s.put(0,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6e1215
{
Step s(m,0x6e1215,6);
s.put(4,4,s.load(0xa188a8u,4));
s.retire();
}
// guest 0x6e121b
{
Step s(m,0x6e121b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e121e
{
Step s(m,0x6e121e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e121f
{
Step s(m,0x6e121f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1220
{
Step s(m,0x6e1220,5);
return s.call(0x6e1210,0x6e0fd0,0x6e1225);
}
L6e1225:
// guest 0x6e1225
{
Step s(m,0x6e1225,3);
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
// guest 0x6e1228
{
Step s(m,0x6e1228,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e122a
{
Step s(m,0x6e122a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e1256;
}
// guest 0x6e122c
{
Step s(m,0x6e122c,5);
s.put(0,4,s.load(0xa6c578u,4));
s.retire();
}
// guest 0x6e1231
{
Step s(m,0x6e1231,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e1233
{
Step s(m,0x6e1233,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e1248;
}
// guest 0x6e1235
{
Step s(m,0x6e1235,6);
s.put(8,4,s.load(0xa188a8u,4));
s.retire();
}
// guest 0x6e123b
{
Step s(m,0x6e123b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e123c
{
Step s(m,0x6e123c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e123d
{
Step s(m,0x6e123d,5);
return s.call(0x6e1210,0x6e0e90,0x6e1242);
}
L6e1242:
// guest 0x6e1242
{
Step s(m,0x6e1242,3);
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
// guest 0x6e1245
{
Step s(m,0x6e1245,2);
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
// guest 0x6e1247
{
Step s(m,0x6e1247,1);
return s.ret(0);
}
L6e1248:
// guest 0x6e1248
{
Step s(m,0x6e1248,5);
s.put(0,4,s.load(0xa188a8u,4));
s.retire();
}
// guest 0x6e124d
{
Step s(m,0x6e124d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e124e
{
Step s(m,0x6e124e,5);
return s.call(0x6e1210,0x6e0f10,0x6e1253);
}
L6e1253:
// guest 0x6e1253
{
Step s(m,0x6e1253,3);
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
L6e1256:
// guest 0x6e1256
{
Step s(m,0x6e1256,2);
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
// guest 0x6e1258
{
Step s(m,0x6e1258,1);
return s.ret(0);
}
}
Transfer fn_6e13f0(Machine& m,u32 pc){
switch(pc){
case 0x6e13f0:goto L6e13f0;
case 0x6e13fc:goto L6e13fc;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e13f0:
// guest 0x6e13f0
{
Step s(m,0x6e13f0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e13f4
{
Step s(m,0x6e13f4,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e13f6
{
Step s(m,0x6e13f6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e13f7
{
Step s(m,0x6e13f7,5);
return s.call(0x6e13f0,0x6e1260,0x6e13fc);
}
L6e13fc:
// guest 0x6e13fc
{
Step s(m,0x6e13fc,3);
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
// guest 0x6e13ff
{
Step s(m,0x6e13ff,1);
return s.ret(0);
}
}
Transfer fn_6e1500(Machine& m,u32 pc){
switch(pc){
case 0x6e1500:goto L6e1500;
case 0x6e1513:goto L6e1513;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e1500:
// guest 0x6e1500
{
Step s(m,0x6e1500,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e1504
{
Step s(m,0x6e1504,6);
s.put(4,4,s.load(0xa17458u,4));
s.retire();
}
// guest 0x6e150a
{
Step s(m,0x6e150a,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e150c
{
Step s(m,0x6e150c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e150d
{
Step s(m,0x6e150d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e150e
{
Step s(m,0x6e150e,5);
return s.call(0x6e1500,0x6e1400,0x6e1513);
}
L6e1513:
// guest 0x6e1513
{
Step s(m,0x6e1513,3);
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
// guest 0x6e1516
{
Step s(m,0x6e1516,1);
return s.ret(0);
}
}
Transfer fn_6e1dc0(Machine& m,u32 pc){
switch(pc){
case 0x6e1dc0:goto L6e1dc0;
case 0x6e1ddb:goto L6e1ddb;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e1dc0:
// guest 0x6e1dc0
{
Step s(m,0x6e1dc0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e1dc4
{
Step s(m,0x6e1dc4,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e1dc8
{
Step s(m,0x6e1dc8,6);
s.put(8,4,s.load(0xa18720u,4));
s.retire();
}
// guest 0x6e1dce
{
Step s(m,0x6e1dce,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1dcf
{
Step s(m,0x6e1dcf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1dd0
{
Step s(m,0x6e1dd0,5);
[[maybe_unused]] const Word t0=0x8d2044u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1dd5
{
Step s(m,0x6e1dd5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e1dd6
{
Step s(m,0x6e1dd6,5);
return s.call(0x6e1dc0,0x6e15d0,0x6e1ddb);
}
L6e1ddb:
// guest 0x6e1ddb
{
Step s(m,0x6e1ddb,3);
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
// guest 0x6e1dde
{
Step s(m,0x6e1dde,1);
return s.ret(0);
}
}
Transfer fn_6e22d0(Machine& m,u32 pc){
switch(pc){
case 0x6e22d0:goto L6e22d0;
case 0x6e2302:goto L6e2302;
case 0x6e2319:goto L6e2319;
case 0x6e2339:goto L6e2339;
case 0x6e2354:goto L6e2354;
case 0x6e2370:goto L6e2370;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e22d0:
// guest 0x6e22d0
{
Step s(m,0x6e22d0,3);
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
// guest 0x6e22d3
{
Step s(m,0x6e22d3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e22d4
{
Step s(m,0x6e22d4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e22d8
{
Step s(m,0x6e22d8,6);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x6e22de
{
Step s(m,0x6e22de,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e22df
{
Step s(m,0x6e22df,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e22e7
{
Step s(m,0x6e22e7,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e2377;
}
// guest 0x6e22ed
{
Step s(m,0x6e22ed,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e22f0
{
Step s(m,0x6e22f0,5);
s.set_flag(512,less(s.reg(0,4),0xa1d1b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1d1b8u^(s.reg(0,4)-0xa1d1b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1d1b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1d1b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e22f5
{
Step s(m,0x6e22f5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e2324;
}
// guest 0x6e22f7
{
Step s(m,0x6e22f7,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e22fc
{
Step s(m,0x6e22fc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e22fd
{
Step s(m,0x6e22fd,5);
return s.call(0x6e22d0,0x6d5670,0x6e2302);
}
L6e2302:
// guest 0x6e2302
{
Step s(m,0x6e2302,3);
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
// guest 0x6e2305
{
Step s(m,0x6e2305,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e2307
{
Step s(m,0x6e2307,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e2324;
}
// guest 0x6e2309
{
Step s(m,0x6e2309,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e230e
{
Step s(m,0x6e230e,5);
[[maybe_unused]] const Word t0=0x8d2f38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2313
{
Step s(m,0x6e2313,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2314
{
Step s(m,0x6e2314,5);
return s.call(0x6e22d0,0x6e0f80,0x6e2319);
}
L6e2319:
// guest 0x6e2319
{
Step s(m,0x6e2319,3);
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
L6e231c:
// guest 0x6e231c
{
Step s(m,0x6e231c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e231d
{
Step s(m,0x6e231d,2);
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
// guest 0x6e231f
{
Step s(m,0x6e231f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e2320
{
Step s(m,0x6e2320,3);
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
// guest 0x6e2323
{
Step s(m,0x6e2323,1);
return s.ret(0);
}
L6e2324:
// guest 0x6e2324
{
Step s(m,0x6e2324,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e2328
{
Step s(m,0x6e2328,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2329
{
Step s(m,0x6e2329,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e232d
{
Step s(m,0x6e232d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e232e
{
Step s(m,0x6e232e,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e2332
{
Step s(m,0x6e2332,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2333
{
Step s(m,0x6e2333,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2334
{
Step s(m,0x6e2334,5);
return s.call(0x6e22d0,0x6fc050,0x6e2339);
}
L6e2339:
// guest 0x6e2339
{
Step s(m,0x6e2339,3);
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
// guest 0x6e233c
{
Step s(m,0x6e233c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e233e
{
Step s(m,0x6e233e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e2377;
}
// guest 0x6e2340
{
Step s(m,0x6e2340,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6e2344:
// guest 0x6e2344
{
Step s(m,0x6e2344,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e2348
{
Step s(m,0x6e2348,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e234c
{
Step s(m,0x6e234c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e234d
{
Step s(m,0x6e234d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e234e
{
Step s(m,0x6e234e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e234f
{
Step s(m,0x6e234f,5);
return s.call(0x6e22d0,0x6de430,0x6e2354);
}
L6e2354:
// guest 0x6e2354
{
Step s(m,0x6e2354,3);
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
// guest 0x6e2357
{
Step s(m,0x6e2357,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e2359
{
Step s(m,0x6e2359,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e231c;
}
// guest 0x6e235b
{
Step s(m,0x6e235b,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e235f
{
Step s(m,0x6e235f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2360
{
Step s(m,0x6e2360,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e2364
{
Step s(m,0x6e2364,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e2365
{
Step s(m,0x6e2365,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e2369
{
Step s(m,0x6e2369,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e236a
{
Step s(m,0x6e236a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e236b
{
Step s(m,0x6e236b,5);
return s.call(0x6e22d0,0x6fc050,0x6e2370);
}
L6e2370:
// guest 0x6e2370
{
Step s(m,0x6e2370,3);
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
// guest 0x6e2373
{
Step s(m,0x6e2373,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e2375
{
Step s(m,0x6e2375,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e2344;
}
L6e2377:
// guest 0x6e2377
{
Step s(m,0x6e2377,7);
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
// guest 0x6e237e
{
Step s(m,0x6e237e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e237f
{
Step s(m,0x6e237f,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x6e2384
{
Step s(m,0x6e2384,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e2385
{
Step s(m,0x6e2385,3);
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
// guest 0x6e2388
{
Step s(m,0x6e2388,1);
return s.ret(0);
}
}
Transfer fn_6e3500(Machine& m,u32 pc){
switch(pc){
case 0x6e3500:goto L6e3500;
case 0x6e3515:goto L6e3515;
case 0x6e3531:goto L6e3531;
case 0x6e354d:goto L6e354d;
case 0x6e3566:goto L6e3566;
case 0x6e3573:goto L6e3573;
case 0x6e3582:goto L6e3582;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3500:
// guest 0x6e3500
{
Step s(m,0x6e3500,2);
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
// guest 0x6e3502
{
Step s(m,0x6e3502,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e351c;
}
// guest 0x6e3504
{
Step s(m,0x6e3504,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e3509
{
Step s(m,0x6e3509,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e350a
{
Step s(m,0x6e350a,5);
[[maybe_unused]] const Word t0=0x8d3050u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e350f
{
Step s(m,0x6e350f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3510
{
Step s(m,0x6e3510,5);
return s.call(0x6e3500,0x6e15d0,0x6e3515);
}
L6e3515:
// guest 0x6e3515
{
Step s(m,0x6e3515,3);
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
// guest 0x6e3518
{
Step s(m,0x6e3518,3);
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
// guest 0x6e351b
{
Step s(m,0x6e351b,1);
return s.ret(0);
}
L6e351c:
// guest 0x6e351c
{
Step s(m,0x6e351c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e351f
{
Step s(m,0x6e351f,5);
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
// guest 0x6e3524
{
Step s(m,0x6e3524,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e358a;
}
// guest 0x6e3526
{
Step s(m,0x6e3526,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e352b
{
Step s(m,0x6e352b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e352c
{
Step s(m,0x6e352c,5);
return s.call(0x6e3500,0x6d5670,0x6e3531);
}
L6e3531:
// guest 0x6e3531
{
Step s(m,0x6e3531,3);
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
// guest 0x6e3534
{
Step s(m,0x6e3534,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3536
{
Step s(m,0x6e3536,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e358a;
}
// guest 0x6e3538
{
Step s(m,0x6e3538,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e353b
{
Step s(m,0x6e353b,5);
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
// guest 0x6e3540
{
Step s(m,0x6e3540,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e356d;
}
// guest 0x6e3542
{
Step s(m,0x6e3542,5);
[[maybe_unused]] const Word t0=0xa1f400u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3547
{
Step s(m,0x6e3547,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3548
{
Step s(m,0x6e3548,5);
return s.call(0x6e3500,0x6d5670,0x6e354d);
}
L6e354d:
// guest 0x6e354d
{
Step s(m,0x6e354d,3);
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
// guest 0x6e3550
{
Step s(m,0x6e3550,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3552
{
Step s(m,0x6e3552,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e356d;
}
// guest 0x6e3554
{
Step s(m,0x6e3554,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e355a
{
Step s(m,0x6e355a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e355b
{
Step s(m,0x6e355b,5);
[[maybe_unused]] const Word t0=0x8d3030u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3560
{
Step s(m,0x6e3560,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3561
{
Step s(m,0x6e3561,5);
return s.call(0x6e3500,0x6e15d0,0x6e3566);
}
L6e3566:
// guest 0x6e3566
{
Step s(m,0x6e3566,3);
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
// guest 0x6e3569
{
Step s(m,0x6e3569,3);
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
// guest 0x6e356c
{
Step s(m,0x6e356c,1);
return s.ret(0);
}
L6e356d:
// guest 0x6e356d
{
Step s(m,0x6e356d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e356e
{
Step s(m,0x6e356e,5);
return s.call(0x6e3500,0x7109d0,0x6e3573);
}
L6e3573:
// guest 0x6e3573
{
Step s(m,0x6e3573,3);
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
// guest 0x6e3576
{
Step s(m,0x6e3576,3);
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
// guest 0x6e3579
{
Step s(m,0x6e3579,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x6e357b
{
Step s(m,0x6e357b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e358f;
}
// guest 0x6e357d
{
Step s(m,0x6e357d,5);
return s.call(0x6e3500,0x6e0fc0,0x6e3582);
}
L6e3582:
// guest 0x6e3582
{
Step s(m,0x6e3582,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3584
{
Step s(m,0x6e3584,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e358f;
}
// guest 0x6e3586
{
Step s(m,0x6e3586,3);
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
// guest 0x6e3589
{
Step s(m,0x6e3589,1);
return s.ret(0);
}
L6e358a:
// guest 0x6e358a
{
Step s(m,0x6e358a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e358d
{
Step s(m,0x6e358d,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
L6e358f:
// guest 0x6e358f
{
Step s(m,0x6e358f,2);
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
// guest 0x6e3591
{
Step s(m,0x6e3591,1);
return s.ret(0);
}
}
Transfer fn_6e35a0(Machine& m,u32 pc){
switch(pc){
case 0x6e35a0:goto L6e35a0;
case 0x6e35b5:goto L6e35b5;
case 0x6e35d0:goto L6e35d0;
case 0x6e35e9:goto L6e35e9;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e35a0:
// guest 0x6e35a0
{
Step s(m,0x6e35a0,2);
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
// guest 0x6e35a2
{
Step s(m,0x6e35a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e35bb;
}
// guest 0x6e35a4
{
Step s(m,0x6e35a4,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e35a9
{
Step s(m,0x6e35a9,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35aa
{
Step s(m,0x6e35aa,5);
[[maybe_unused]] const Word t0=0x8d3050u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35af
{
Step s(m,0x6e35af,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35b0
{
Step s(m,0x6e35b0,5);
return s.call(0x6e35a0,0x6e15d0,0x6e35b5);
}
L6e35b5:
// guest 0x6e35b5
{
Step s(m,0x6e35b5,3);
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
// guest 0x6e35b8
{
Step s(m,0x6e35b8,2);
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
// guest 0x6e35ba
{
Step s(m,0x6e35ba,1);
return s.ret(0);
}
L6e35bb:
// guest 0x6e35bb
{
Step s(m,0x6e35bb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e35be
{
Step s(m,0x6e35be,5);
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
// guest 0x6e35c3
{
Step s(m,0x6e35c3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e35ef;
}
// guest 0x6e35c5
{
Step s(m,0x6e35c5,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35ca
{
Step s(m,0x6e35ca,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35cb
{
Step s(m,0x6e35cb,5);
return s.call(0x6e35a0,0x6d5670,0x6e35d0);
}
L6e35d0:
// guest 0x6e35d0
{
Step s(m,0x6e35d0,3);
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
// guest 0x6e35d3
{
Step s(m,0x6e35d3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e35d5
{
Step s(m,0x6e35d5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e35ef;
}
// guest 0x6e35d7
{
Step s(m,0x6e35d7,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e35dd
{
Step s(m,0x6e35dd,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35de
{
Step s(m,0x6e35de,5);
[[maybe_unused]] const Word t0=0x8d306cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35e3
{
Step s(m,0x6e35e3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e35e4
{
Step s(m,0x6e35e4,5);
return s.call(0x6e35a0,0x6e15d0,0x6e35e9);
}
L6e35e9:
// guest 0x6e35e9
{
Step s(m,0x6e35e9,3);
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
// guest 0x6e35ec
{
Step s(m,0x6e35ec,2);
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
// guest 0x6e35ee
{
Step s(m,0x6e35ee,1);
return s.ret(0);
}
L6e35ef:
// guest 0x6e35ef
{
Step s(m,0x6e35ef,3);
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
// guest 0x6e35f2
{
Step s(m,0x6e35f2,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e35f4
{
Step s(m,0x6e35f4,1);
return s.ret(0);
}
}
Transfer fn_6e3600(Machine& m,u32 pc){
switch(pc){
case 0x6e3600:goto L6e3600;
case 0x6e3615:goto L6e3615;
case 0x6e3630:goto L6e3630;
case 0x6e3649:goto L6e3649;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3600:
// guest 0x6e3600
{
Step s(m,0x6e3600,2);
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
// guest 0x6e3602
{
Step s(m,0x6e3602,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e361b;
}
// guest 0x6e3604
{
Step s(m,0x6e3604,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e3609
{
Step s(m,0x6e3609,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e360a
{
Step s(m,0x6e360a,5);
[[maybe_unused]] const Word t0=0x8d3050u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e360f
{
Step s(m,0x6e360f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3610
{
Step s(m,0x6e3610,5);
return s.call(0x6e3600,0x6e15d0,0x6e3615);
}
L6e3615:
// guest 0x6e3615
{
Step s(m,0x6e3615,3);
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
// guest 0x6e3618
{
Step s(m,0x6e3618,2);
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
// guest 0x6e361a
{
Step s(m,0x6e361a,1);
return s.ret(0);
}
L6e361b:
// guest 0x6e361b
{
Step s(m,0x6e361b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e361e
{
Step s(m,0x6e361e,5);
s.set_flag(512,less(s.reg(0,4),0xa23b20u,32));
s.set_flag(516,((s.reg(0,4)^0xa23b20u^(s.reg(0,4)-0xa23b20u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa23b20u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa23b20u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3623
{
Step s(m,0x6e3623,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e364f;
}
// guest 0x6e3625
{
Step s(m,0x6e3625,5);
[[maybe_unused]] const Word t0=0xa23b20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e362a
{
Step s(m,0x6e362a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e362b
{
Step s(m,0x6e362b,5);
return s.call(0x6e3600,0x6d5670,0x6e3630);
}
L6e3630:
// guest 0x6e3630
{
Step s(m,0x6e3630,3);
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
// guest 0x6e3633
{
Step s(m,0x6e3633,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3635
{
Step s(m,0x6e3635,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e364f;
}
// guest 0x6e3637
{
Step s(m,0x6e3637,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e363d
{
Step s(m,0x6e363d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e363e
{
Step s(m,0x6e363e,5);
[[maybe_unused]] const Word t0=0x8d308cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3643
{
Step s(m,0x6e3643,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3644
{
Step s(m,0x6e3644,5);
return s.call(0x6e3600,0x6e15d0,0x6e3649);
}
L6e3649:
// guest 0x6e3649
{
Step s(m,0x6e3649,3);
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
// guest 0x6e364c
{
Step s(m,0x6e364c,2);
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
// guest 0x6e364e
{
Step s(m,0x6e364e,1);
return s.ret(0);
}
L6e364f:
// guest 0x6e364f
{
Step s(m,0x6e364f,3);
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
// guest 0x6e3652
{
Step s(m,0x6e3652,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e3654
{
Step s(m,0x6e3654,1);
return s.ret(0);
}
}
Transfer fn_6e3c20(Machine& m,u32 pc){
switch(pc){
case 0x6e3c20:goto L6e3c20;
case 0x6e3c3e:goto L6e3c3e;
case 0x6e3c53:goto L6e3c53;
case 0x6e3c62:goto L6e3c62;
case 0x6e3cbf:goto L6e3cbf;
case 0x6e3cfa:goto L6e3cfa;
case 0x6e3d0a:goto L6e3d0a;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3c20:
// guest 0x6e3c20
{
Step s(m,0x6e3c20,3);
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
// guest 0x6e3c23
{
Step s(m,0x6e3c23,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x6e3c28
{
Step s(m,0x6e3c28,2);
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
// guest 0x6e3c2a
{
Step s(m,0x6e3c2a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e3c2e
{
Step s(m,0x6e3c2e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c2f
{
Step s(m,0x6e3c2f,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3c33
{
Step s(m,0x6e3c33,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e3c37
{
Step s(m,0x6e3c37,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c38
{
Step s(m,0x6e3c38,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c39
{
Step s(m,0x6e3c39,5);
return s.call(0x6e3c20,0x6e3680,0x6e3c3e);
}
L6e3c3e:
// guest 0x6e3c3e
{
Step s(m,0x6e3c3e,3);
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
// guest 0x6e3c41
{
Step s(m,0x6e3c41,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3c43
{
Step s(m,0x6e3c43,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e3c57;
}
L6e3c45:
// guest 0x6e3c45
{
Step s(m,0x6e3c45,2);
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
// guest 0x6e3c47
{
Step s(m,0x6e3c47,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3c48
{
Step s(m,0x6e3c48,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3c4c
{
Step s(m,0x6e3c4c,2);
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
// guest 0x6e3c4e
{
Step s(m,0x6e3c4e,5);
return s.call(0x6e3c20,0x694b8e,0x6e3c53);
}
L6e3c53:
// guest 0x6e3c53
{
Step s(m,0x6e3c53,3);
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
// guest 0x6e3c56
{
Step s(m,0x6e3c56,1);
return s.ret(0);
}
L6e3c57:
// guest 0x6e3c57
{
Step s(m,0x6e3c57,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e3c5b
{
Step s(m,0x6e3c5b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c5c
{
Step s(m,0x6e3c5c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c5d
{
Step s(m,0x6e3c5d,5);
return s.call(0x6e3c20,0x6e37c0,0x6e3c62);
}
L6e3c62:
// guest 0x6e3c62
{
Step s(m,0x6e3c62,3);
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
// guest 0x6e3c65
{
Step s(m,0x6e3c65,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3c67
{
Step s(m,0x6e3c67,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e3c45;
}
// guest 0x6e3c69
{
Step s(m,0x6e3c69,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3c6d
{
Step s(m,0x6e3c6d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c6e
{
Step s(m,0x6e3c6e,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3c72
{
Step s(m,0x6e3c72,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e3c75
{
Step s(m,0x6e3c75,2);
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
// guest 0x6e3c77
{
Step s(m,0x6e3c77,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e3cdd;
}
// guest 0x6e3c79
{
Step s(m,0x6e3c79,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3c7c
{
Step s(m,0x6e3c7c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3c7f
{
Step s(m,0x6e3c7f,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(0,4,zext(t2,16,32));
s.retire();
}
// guest 0x6e3c83
{
Step s(m,0x6e3c83,5);
s.set_flag(512,less(s.reg(0,4),0xffu,32));
s.set_flag(516,((s.reg(0,4)^0xffu^(s.reg(0,4)-0xffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3c88
{
Step s(m,0x6e3c88,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c89
{
Step s(m,0x6e3c89,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6e3c99;
}
// guest 0x6e3c8b
{
Step s(m,0x6e3c8b,5);
[[maybe_unused]] const Word t0=0x8d3160u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c90
{
Step s(m,0x6e3c90,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c92
{
Step s(m,0x6e3c92,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e3c96
{
Step s(m,0x6e3c96,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3c97
{
Step s(m,0x6e3c97,2);
s.retire();
goto L6e3cba;
}
L6e3c99:
// guest 0x6e3c99
{
Step s(m,0x6e3c99,5);
s.set_flag(512,less(s.reg(0,4),0xffffu,32));
s.set_flag(516,((s.reg(0,4)^0xffffu^(s.reg(0,4)-0xffffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xffffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xffffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3c9e
{
Step s(m,0x6e3c9e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6e3cae;
}
// guest 0x6e3ca0
{
Step s(m,0x6e3ca0,5);
[[maybe_unused]] const Word t0=0x8d3158u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ca5
{
Step s(m,0x6e3ca5,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ca7
{
Step s(m,0x6e3ca7,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e3cab
{
Step s(m,0x6e3cab,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cac
{
Step s(m,0x6e3cac,2);
s.retire();
goto L6e3cba;
}
L6e3cae:
// guest 0x6e3cae
{
Step s(m,0x6e3cae,5);
[[maybe_unused]] const Word t0=0x8d3150u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cb3
{
Step s(m,0x6e3cb3,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cb5
{
Step s(m,0x6e3cb5,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e3cb9
{
Step s(m,0x6e3cb9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6e3cba:
// guest 0x6e3cba
{
Step s(m,0x6e3cba,5);
return s.call(0x6e3c20,0x724fe0,0x6e3cbf);
}
L6e3cbf:
// guest 0x6e3cbf
{
Step s(m,0x6e3cbf,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3cc2
{
Step s(m,0x6e3cc2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3cc5
{
Step s(m,0x6e3cc5,3);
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
// guest 0x6e3cc8
{
Step s(m,0x6e3cc8,3);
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
// guest 0x6e3ccb
{
Step s(m,0x6e3ccb,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ccc
{
Step s(m,0x6e3ccc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ccd
{
Step s(m,0x6e3ccd,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e3cd1
{
Step s(m,0x6e3cd1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cd2
{
Step s(m,0x6e3cd2,3);
s.set_flag(512,carry(s.reg(4,4),0x14u,32));
s.set_flag(516,((s.reg(4,4)^0x14u^(s.reg(4,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x14u,32));
s.put(4,4,add(s.reg(4,4),0x14u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3cd5
{
Step s(m,0x6e3cd5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cd6
{
Step s(m,0x6e3cd6,5);
[[maybe_unused]] const Word t0=0x8d3108u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cdb
{
Step s(m,0x6e3cdb,2);
s.retire();
goto L6e3cf5;
}
L6e3cdd:
// guest 0x6e3cdd
{
Step s(m,0x6e3cdd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3ce0
{
Step s(m,0x6e3ce0,3);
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
// guest 0x6e3ce3
{
Step s(m,0x6e3ce3,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ce4
{
Step s(m,0x6e3ce4,3);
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
// guest 0x6e3ce7
{
Step s(m,0x6e3ce7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3ce8
{
Step s(m,0x6e3ce8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3ceb
{
Step s(m,0x6e3ceb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cec
{
Step s(m,0x6e3cec,3);
s.set_flag(512,carry(s.reg(0,4),0x14u,32));
s.set_flag(516,((s.reg(0,4)^0x14u^(s.reg(0,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x14u,32));
s.put(0,4,add(s.reg(0,4),0x14u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3cef
{
Step s(m,0x6e3cef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3cf0
{
Step s(m,0x6e3cf0,5);
[[maybe_unused]] const Word t0=0x8d30c0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6e3cf5:
// guest 0x6e3cf5
{
Step s(m,0x6e3cf5,5);
return s.call(0x6e3c20,0x6f2070,0x6e3cfa);
}
L6e3cfa:
// guest 0x6e3cfa
{
Step s(m,0x6e3cfa,4);
[[maybe_unused]] const Word t0=add(0x38u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3cfe
{
Step s(m,0x6e3cfe,3);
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
// guest 0x6e3d01
{
Step s(m,0x6e3d01,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3d02
{
Step s(m,0x6e3d02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3d03
{
Step s(m,0x6e3d03,2);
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
// guest 0x6e3d05
{
Step s(m,0x6e3d05,5);
return s.call(0x6e3c20,0x694b8e,0x6e3d0a);
}
L6e3d0a:
// guest 0x6e3d0a
{
Step s(m,0x6e3d0a,3);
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
// guest 0x6e3d0d
{
Step s(m,0x6e3d0d,1);
return s.ret(0);
}
}
Transfer fn_6e3d10(Machine& m,u32 pc){
switch(pc){
case 0x6e3d10:goto L6e3d10;
case 0x6e3d3e:goto L6e3d3e;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3d10:
// guest 0x6e3d10
{
Step s(m,0x6e3d10,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3d14
{
Step s(m,0x6e3d14,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3d18
{
Step s(m,0x6e3d18,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3d1c
{
Step s(m,0x6e3d1c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d1d
{
Step s(m,0x6e3d1d,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3d21
{
Step s(m,0x6e3d21,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d22
{
Step s(m,0x6e3d22,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3d26
{
Step s(m,0x6e3d26,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d27
{
Step s(m,0x6e3d27,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3d2b
{
Step s(m,0x6e3d2b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d2c
{
Step s(m,0x6e3d2c,5);
s.put(0,4,s.load(0xa17fb4u,4));
s.retire();
}
// guest 0x6e3d31
{
Step s(m,0x6e3d31,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d32
{
Step s(m,0x6e3d32,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d33
{
Step s(m,0x6e3d33,5);
[[maybe_unused]] const Word t0=0x8d3168u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d38
{
Step s(m,0x6e3d38,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d39
{
Step s(m,0x6e3d39,5);
return s.call(0x6e3d10,0x703870,0x6e3d3e);
}
L6e3d3e:
// guest 0x6e3d3e
{
Step s(m,0x6e3d3e,3);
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
// guest 0x6e3d41
{
Step s(m,0x6e3d41,1);
return s.ret(0);
}
}
Transfer fn_6e3d90(Machine& m,u32 pc){
switch(pc){
case 0x6e3d90:goto L6e3d90;
case 0x6e3dad:goto L6e3dad;
case 0x6e3dc6:goto L6e3dc6;
case 0x6e3df7:goto L6e3df7;
case 0x6e3e15:goto L6e3e15;
case 0x6e3e3b:goto L6e3e3b;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3d90:
// guest 0x6e3d90
{
Step s(m,0x6e3d90,3);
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
// guest 0x6e3d93
{
Step s(m,0x6e3d93,2);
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
// guest 0x6e3d95
{
Step s(m,0x6e3d95,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3d96
{
Step s(m,0x6e3d96,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3d9a
{
Step s(m,0x6e3d9a,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e3d9e
{
Step s(m,0x6e3d9e,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e3da2
{
Step s(m,0x6e3da2,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e3da6
{
Step s(m,0x6e3da6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3da7
{
Step s(m,0x6e3da7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3da8
{
Step s(m,0x6e3da8,5);
return s.call(0x6e3d90,0x6e36f0,0x6e3dad);
}
L6e3dad:
// guest 0x6e3dad
{
Step s(m,0x6e3dad,3);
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
// guest 0x6e3db0
{
Step s(m,0x6e3db0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3db2
{
Step s(m,0x6e3db2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e3dbb;
}
L6e3db4:
// guest 0x6e3db4
{
Step s(m,0x6e3db4,2);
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
// guest 0x6e3db6
{
Step s(m,0x6e3db6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3db7
{
Step s(m,0x6e3db7,3);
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
// guest 0x6e3dba
{
Step s(m,0x6e3dba,1);
return s.ret(0);
}
L6e3dbb:
// guest 0x6e3dbb
{
Step s(m,0x6e3dbb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e3dbf
{
Step s(m,0x6e3dbf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3dc0
{
Step s(m,0x6e3dc0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3dc1
{
Step s(m,0x6e3dc1,5);
return s.call(0x6e3d90,0x6e3830,0x6e3dc6);
}
L6e3dc6:
// guest 0x6e3dc6
{
Step s(m,0x6e3dc6,3);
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
// guest 0x6e3dc9
{
Step s(m,0x6e3dc9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3dcb
{
Step s(m,0x6e3dcb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e3db4;
}
// guest 0x6e3dcd
{
Step s(m,0x6e3dcd,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3dd1
{
Step s(m,0x6e3dd1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3dd2
{
Step s(m,0x6e3dd2,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3dd6
{
Step s(m,0x6e3dd6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e3dd9
{
Step s(m,0x6e3dd9,2);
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
// guest 0x6e3ddb
{
Step s(m,0x6e3ddb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e3e1e;
}
// guest 0x6e3ddd
{
Step s(m,0x6e3ddd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3de0
{
Step s(m,0x6e3de0,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(4,4,zext(t3,8,32));
s.retire();
}
// guest 0x6e3de5
{
Step s(m,0x6e3de5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3de6
{
Step s(m,0x6e3de6,5);
[[maybe_unused]] const Word t0=0x8d31f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3deb
{
Step s(m,0x6e3deb,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e3def
{
Step s(m,0x6e3def,2);
[[maybe_unused]] const Word t0=0x4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3df1
{
Step s(m,0x6e3df1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3df2
{
Step s(m,0x6e3df2,5);
return s.call(0x6e3d90,0x724fe0,0x6e3df7);
}
L6e3df7:
// guest 0x6e3df7
{
Step s(m,0x6e3df7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3dfa
{
Step s(m,0x6e3dfa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3dfd
{
Step s(m,0x6e3dfd,3);
s.set_flag(512,carry(s.reg(0,4),0x14u,32));
s.set_flag(516,((s.reg(0,4)^0x14u^(s.reg(0,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x14u,32));
s.put(0,4,add(s.reg(0,4),0x14u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3e00
{
Step s(m,0x6e3e00,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e01
{
Step s(m,0x6e3e01,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e02
{
Step s(m,0x6e3e02,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e3e06
{
Step s(m,0x6e3e06,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e07
{
Step s(m,0x6e3e07,3);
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
// guest 0x6e3e0a
{
Step s(m,0x6e3e0a,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e0b
{
Step s(m,0x6e3e0b,5);
[[maybe_unused]] const Word t0=0x8d31b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e10
{
Step s(m,0x6e3e10,5);
return s.call(0x6e3d90,0x6f2070,0x6e3e15);
}
L6e3e15:
// guest 0x6e3e15
{
Step s(m,0x6e3e15,3);
s.set_flag(512,carry(s.reg(16,4),0x24u,32));
s.set_flag(516,((s.reg(16,4)^0x24u^(s.reg(16,4)+0x24u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x24u,32));
s.put(16,4,add(s.reg(16,4),0x24u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3e18
{
Step s(m,0x6e3e18,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3e19
{
Step s(m,0x6e3e19,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3e1a
{
Step s(m,0x6e3e1a,3);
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
// guest 0x6e3e1d
{
Step s(m,0x6e3e1d,1);
return s.ret(0);
}
L6e3e1e:
// guest 0x6e3e1e
{
Step s(m,0x6e3e1e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3e21
{
Step s(m,0x6e3e21,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3e24
{
Step s(m,0x6e3e24,3);
s.set_flag(512,carry(s.reg(4,4),0x14u,32));
s.set_flag(516,((s.reg(4,4)^0x14u^(s.reg(4,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x14u,32));
s.put(4,4,add(s.reg(4,4),0x14u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e3e27
{
Step s(m,0x6e3e27,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e28
{
Step s(m,0x6e3e28,3);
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
// guest 0x6e3e2b
{
Step s(m,0x6e3e2b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e2c
{
Step s(m,0x6e3e2c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e2d
{
Step s(m,0x6e3e2d,3);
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
// guest 0x6e3e30
{
Step s(m,0x6e3e30,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e31
{
Step s(m,0x6e3e31,5);
[[maybe_unused]] const Word t0=0x8d3170u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e36
{
Step s(m,0x6e3e36,5);
return s.call(0x6e3d90,0x6f2070,0x6e3e3b);
}
L6e3e3b:
// guest 0x6e3e3b
{
Step s(m,0x6e3e3b,3);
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
// guest 0x6e3e3e
{
Step s(m,0x6e3e3e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3e3f
{
Step s(m,0x6e3e3f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3e40
{
Step s(m,0x6e3e40,3);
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
// guest 0x6e3e43
{
Step s(m,0x6e3e43,1);
return s.ret(0);
}
}
Transfer fn_6e3e50(Machine& m,u32 pc){
switch(pc){
case 0x6e3e50:goto L6e3e50;
case 0x6e3e7e:goto L6e3e7e;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3e50:
// guest 0x6e3e50
{
Step s(m,0x6e3e50,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3e54
{
Step s(m,0x6e3e54,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3e58
{
Step s(m,0x6e3e58,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3e5c
{
Step s(m,0x6e3e5c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e5d
{
Step s(m,0x6e3e5d,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3e61
{
Step s(m,0x6e3e61,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e62
{
Step s(m,0x6e3e62,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3e66
{
Step s(m,0x6e3e66,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e67
{
Step s(m,0x6e3e67,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e3e6b
{
Step s(m,0x6e3e6b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e6c
{
Step s(m,0x6e3e6c,5);
s.put(0,4,s.load(0xa18044u,4));
s.retire();
}
// guest 0x6e3e71
{
Step s(m,0x6e3e71,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e72
{
Step s(m,0x6e3e72,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e73
{
Step s(m,0x6e3e73,5);
[[maybe_unused]] const Word t0=0x8d31f8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e78
{
Step s(m,0x6e3e78,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3e79
{
Step s(m,0x6e3e79,5);
return s.call(0x6e3e50,0x703870,0x6e3e7e);
}
L6e3e7e:
// guest 0x6e3e7e
{
Step s(m,0x6e3e7e,3);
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
// guest 0x6e3e81
{
Step s(m,0x6e3e81,1);
return s.ret(0);
}
}
Transfer fn_6e3fa0(Machine& m,u32 pc){
switch(pc){
case 0x6e3fa0:goto L6e3fa0;
case 0x6e3fbe:goto L6e3fbe;
case 0x6e3fd3:goto L6e3fd3;
case 0x6e3fe2:goto L6e3fe2;
case 0x6e403f:goto L6e403f;
case 0x6e406c:goto L6e406c;
case 0x6e407c:goto L6e407c;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e3fa0:
// guest 0x6e3fa0
{
Step s(m,0x6e3fa0,3);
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
// guest 0x6e3fa3
{
Step s(m,0x6e3fa3,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x6e3fa8
{
Step s(m,0x6e3fa8,2);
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
// guest 0x6e3faa
{
Step s(m,0x6e3faa,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e3fae
{
Step s(m,0x6e3fae,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3faf
{
Step s(m,0x6e3faf,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3fb3
{
Step s(m,0x6e3fb3,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e3fb7
{
Step s(m,0x6e3fb7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3fb8
{
Step s(m,0x6e3fb8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3fb9
{
Step s(m,0x6e3fb9,5);
return s.call(0x6e3fa0,0x6e3680,0x6e3fbe);
}
L6e3fbe:
// guest 0x6e3fbe
{
Step s(m,0x6e3fbe,3);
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
// guest 0x6e3fc1
{
Step s(m,0x6e3fc1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3fc3
{
Step s(m,0x6e3fc3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e3fd7;
}
L6e3fc5:
// guest 0x6e3fc5
{
Step s(m,0x6e3fc5,2);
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
// guest 0x6e3fc7
{
Step s(m,0x6e3fc7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e3fc8
{
Step s(m,0x6e3fc8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3fcc
{
Step s(m,0x6e3fcc,2);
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
// guest 0x6e3fce
{
Step s(m,0x6e3fce,5);
return s.call(0x6e3fa0,0x694b8e,0x6e3fd3);
}
L6e3fd3:
// guest 0x6e3fd3
{
Step s(m,0x6e3fd3,3);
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
// guest 0x6e3fd6
{
Step s(m,0x6e3fd6,1);
return s.ret(0);
}
L6e3fd7:
// guest 0x6e3fd7
{
Step s(m,0x6e3fd7,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e3fdb
{
Step s(m,0x6e3fdb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3fdc
{
Step s(m,0x6e3fdc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3fdd
{
Step s(m,0x6e3fdd,5);
return s.call(0x6e3fa0,0x6e37c0,0x6e3fe2);
}
L6e3fe2:
// guest 0x6e3fe2
{
Step s(m,0x6e3fe2,3);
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
// guest 0x6e3fe5
{
Step s(m,0x6e3fe5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e3fe7
{
Step s(m,0x6e3fe7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e3fc5;
}
// guest 0x6e3fe9
{
Step s(m,0x6e3fe9,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3fed
{
Step s(m,0x6e3fed,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e3fee
{
Step s(m,0x6e3fee,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e3ff2
{
Step s(m,0x6e3ff2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e3ff5
{
Step s(m,0x6e3ff5,2);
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
// guest 0x6e3ff7
{
Step s(m,0x6e3ff7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e4056;
}
// guest 0x6e3ff9
{
Step s(m,0x6e3ff9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e3ffc
{
Step s(m,0x6e3ffc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e3fff
{
Step s(m,0x6e3fff,4);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(0,4,zext(t2,16,32));
s.retire();
}
// guest 0x6e4003
{
Step s(m,0x6e4003,5);
s.set_flag(512,less(s.reg(0,4),0xffu,32));
s.set_flag(516,((s.reg(0,4)^0xffu^(s.reg(0,4)-0xffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e4008
{
Step s(m,0x6e4008,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4009
{
Step s(m,0x6e4009,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6e4019;
}
// guest 0x6e400b
{
Step s(m,0x6e400b,5);
[[maybe_unused]] const Word t0=0x8d3160u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4010
{
Step s(m,0x6e4010,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4012
{
Step s(m,0x6e4012,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e4016
{
Step s(m,0x6e4016,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4017
{
Step s(m,0x6e4017,2);
s.retire();
goto L6e403a;
}
L6e4019:
// guest 0x6e4019
{
Step s(m,0x6e4019,5);
s.set_flag(512,less(s.reg(0,4),0xffffu,32));
s.set_flag(516,((s.reg(0,4)^0xffffu^(s.reg(0,4)-0xffffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xffffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xffffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e401e
{
Step s(m,0x6e401e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6e402e;
}
// guest 0x6e4020
{
Step s(m,0x6e4020,5);
[[maybe_unused]] const Word t0=0x8d3158u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4025
{
Step s(m,0x6e4025,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4027
{
Step s(m,0x6e4027,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e402b
{
Step s(m,0x6e402b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e402c
{
Step s(m,0x6e402c,2);
s.retire();
goto L6e403a;
}
L6e402e:
// guest 0x6e402e
{
Step s(m,0x6e402e,5);
[[maybe_unused]] const Word t0=0x8d3150u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4033
{
Step s(m,0x6e4033,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4035
{
Step s(m,0x6e4035,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e4039
{
Step s(m,0x6e4039,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6e403a:
// guest 0x6e403a
{
Step s(m,0x6e403a,5);
return s.call(0x6e3fa0,0x724fe0,0x6e403f);
}
L6e403f:
// guest 0x6e403f
{
Step s(m,0x6e403f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e4042
{
Step s(m,0x6e4042,3);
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
// guest 0x6e4045
{
Step s(m,0x6e4045,3);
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
// guest 0x6e4048
{
Step s(m,0x6e4048,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4049
{
Step s(m,0x6e4049,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e404a
{
Step s(m,0x6e404a,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e404e
{
Step s(m,0x6e404e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e404f
{
Step s(m,0x6e404f,5);
[[maybe_unused]] const Word t0=0x8d3244u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4054
{
Step s(m,0x6e4054,2);
s.retire();
goto L6e4067;
}
L6e4056:
// guest 0x6e4056
{
Step s(m,0x6e4056,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e4059
{
Step s(m,0x6e4059,3);
s.set_flag(512,carry(s.reg(4,4),0x14u,32));
s.set_flag(516,((s.reg(4,4)^0x14u^(s.reg(4,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x14u,32));
s.put(4,4,add(s.reg(4,4),0x14u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e405c
{
Step s(m,0x6e405c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e405d
{
Step s(m,0x6e405d,3);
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
// guest 0x6e4060
{
Step s(m,0x6e4060,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4061
{
Step s(m,0x6e4061,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4062
{
Step s(m,0x6e4062,5);
[[maybe_unused]] const Word t0=0x8d320cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6e4067:
// guest 0x6e4067
{
Step s(m,0x6e4067,5);
return s.call(0x6e3fa0,0x6f2070,0x6e406c);
}
L6e406c:
// guest 0x6e406c
{
Step s(m,0x6e406c,4);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e4070
{
Step s(m,0x6e4070,3);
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
// guest 0x6e4073
{
Step s(m,0x6e4073,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e4074
{
Step s(m,0x6e4074,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e4075
{
Step s(m,0x6e4075,2);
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
// guest 0x6e4077
{
Step s(m,0x6e4077,5);
return s.call(0x6e3fa0,0x694b8e,0x6e407c);
}
L6e407c:
// guest 0x6e407c
{
Step s(m,0x6e407c,3);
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
// guest 0x6e407f
{
Step s(m,0x6e407f,1);
return s.ret(0);
}
}
Transfer fn_6e4080(Machine& m,u32 pc){
switch(pc){
case 0x6e4080:goto L6e4080;
case 0x6e40aa:goto L6e40aa;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e4080:
// guest 0x6e4080
{
Step s(m,0x6e4080,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e4084
{
Step s(m,0x6e4084,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e4088
{
Step s(m,0x6e4088,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e408c
{
Step s(m,0x6e408c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e408d
{
Step s(m,0x6e408d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e4091
{
Step s(m,0x6e4091,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4092
{
Step s(m,0x6e4092,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e4096
{
Step s(m,0x6e4096,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e4097
{
Step s(m,0x6e4097,6);
s.put(8,4,s.load(0xa18288u,4));
s.retire();
}
// guest 0x6e409d
{
Step s(m,0x6e409d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e409e
{
Step s(m,0x6e409e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e409f
{
Step s(m,0x6e409f,5);
[[maybe_unused]] const Word t0=0x8d3280u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e40a4
{
Step s(m,0x6e40a4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e40a5
{
Step s(m,0x6e40a5,5);
return s.call(0x6e4080,0x703870,0x6e40aa);
}
L6e40aa:
// guest 0x6e40aa
{
Step s(m,0x6e40aa,3);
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
// guest 0x6e40ad
{
Step s(m,0x6e40ad,1);
return s.ret(0);
}
}
Transfer fn_6e5360(Machine& m,u32 pc){
switch(pc){
case 0x6e5360:goto L6e5360;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5360:
// guest 0x6e5360
{
Step s(m,0x6e5360,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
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
// guest 0x6e5365
{
Step s(m,0x6e5365,5);
s.put(0,4,0xa191e4u);
s.retire();
}
// guest 0x6e536a
{
Step s(m,0x6e536a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5371;
}
// guest 0x6e536c
{
Step s(m,0x6e536c,5);
s.put(0,4,0xa191d8u);
s.retire();
}
L6e5371:
// guest 0x6e5371
{
Step s(m,0x6e5371,3);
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
// guest 0x6e5374
{
Step s(m,0x6e5374,1);
return s.ret(0);
}
}
Transfer fn_6e5590(Machine& m,u32 pc){
switch(pc){
case 0x6e5590:goto L6e5590;
case 0x6e55c4:goto L6e55c4;
case 0x6e55eb:goto L6e55eb;
case 0x6e5627:goto L6e5627;
case 0x6e567a:goto L6e567a;
case 0x6e56af:goto L6e56af;
case 0x6e56de:goto L6e56de;
case 0x6e56f2:goto L6e56f2;
case 0x6e5706:goto L6e5706;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5590:
// guest 0x6e5590
{
Step s(m,0x6e5590,6);
s.set_flag(512,less(s.reg(16,4),0x208u,32));
s.set_flag(516,((s.reg(16,4)^0x208u^(s.reg(16,4)-0x208u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x208u,32));
s.put(16,4,sub(s.reg(16,4),0x208u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e5596
{
Step s(m,0x6e5596,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x6e559b
{
Step s(m,0x6e559b,2);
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
// guest 0x6e559d
{
Step s(m,0x6e559d,7);
[[maybe_unused]] const Word t0=add(0x204u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e55a4
{
Step s(m,0x6e55a4,7);
[[maybe_unused]] const Word t0=add(0x210u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e55ab
{
Step s(m,0x6e55ab,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55ac
{
Step s(m,0x6e55ac,7);
[[maybe_unused]] const Word t0=add(0x218u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6e55b3
{
Step s(m,0x6e55b3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55b4
{
Step s(m,0x6e55b4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55b5
{
Step s(m,0x6e55b5,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e55b9
{
Step s(m,0x6e55b9,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x6e55bb
{
Step s(m,0x6e55bb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(24,4,t0);
s.retire();
}
// guest 0x6e55bf
{
Step s(m,0x6e55bf,5);
return s.call(0x6e5590,0x6e0fc0,0x6e55c4);
}
L6e55c4:
// guest 0x6e55c4
{
Step s(m,0x6e55c4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e55c6
{
Step s(m,0x6e55c6,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e56f5;
}
// guest 0x6e55cc
{
Step s(m,0x6e55cc,2);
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
// guest 0x6e55ce
{
Step s(m,0x6e55ce,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e56e5;
}
// guest 0x6e55d4
{
Step s(m,0x6e55d4,2);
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
// guest 0x6e55d6
{
Step s(m,0x6e55d6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5602;
}
// guest 0x6e55d8
{
Step s(m,0x6e55d8,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55d9
{
Step s(m,0x6e55d9,5);
[[maybe_unused]] const Word t0=0x8d3610u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55de
{
Step s(m,0x6e55de,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x6e55e0
{
Step s(m,0x6e55e0,5);
[[maybe_unused]] const Word t0=0x200u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55e5
{
Step s(m,0x6e55e5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e55e6
{
Step s(m,0x6e55e6,5);
return s.call(0x6e5590,0x724fe0,0x6e55eb);
}
L6e55eb:
// guest 0x6e55eb
{
Step s(m,0x6e55eb,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e55ed
{
Step s(m,0x6e55ed,3);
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
// guest 0x6e55f0
{
Step s(m,0x6e55f0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L6e55f3:
// guest 0x6e55f3
{
Step s(m,0x6e55f3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6e55f5
{
Step s(m,0x6e55f5,3);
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
// guest 0x6e55f8
{
Step s(m,0x6e55f8,2);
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
// guest 0x6e55fa
{
Step s(m,0x6e55fa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e55f3;
}
// guest 0x6e55fc
{
Step s(m,0x6e55fc,2);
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
// guest 0x6e55fe
{
Step s(m,0x6e55fe,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
L6e5602:
// guest 0x6e5602
{
Step s(m,0x6e5602,7);
[[maybe_unused]] const Word t0=add(0x218u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5609
{
Step s(m,0x6e5609,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e560b
{
Step s(m,0x6e560b,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e569a;
}
// guest 0x6e5611
{
Step s(m,0x6e5611,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5612
{
Step s(m,0x6e5612,7);
[[maybe_unused]] const Word t0=add(0x214u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e5619
{
Step s(m,0x6e5619,5);
[[maybe_unused]] const Word t0=0x8d3604u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e561e
{
Step s(m,0x6e561e,2);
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
// guest 0x6e5620
{
Step s(m,0x6e5620,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5621
{
Step s(m,0x6e5621,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5622
{
Step s(m,0x6e5622,5);
return s.call(0x6e5590,0x724fe0,0x6e5627);
}
L6e5627:
// guest 0x6e5627
{
Step s(m,0x6e5627,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e5629
{
Step s(m,0x6e5629,3);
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
// guest 0x6e562c
{
Step s(m,0x6e562c,2);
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
// guest 0x6e562e
{
Step s(m,0x6e562e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L6e5631:
// guest 0x6e5631
{
Step s(m,0x6e5631,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6e5633
{
Step s(m,0x6e5633,3);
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
// guest 0x6e5636
{
Step s(m,0x6e5636,2);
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
// guest 0x6e5638
{
Step s(m,0x6e5638,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5631;
}
// guest 0x6e563a
{
Step s(m,0x6e563a,2);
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
// guest 0x6e563c
{
Step s(m,0x6e563c,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e563e
{
Step s(m,0x6e563e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
// guest 0x6e5640
{
Step s(m,0x6e5640,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6e56c4;
}
L6e5646:
// guest 0x6e5646
{
Step s(m,0x6e5646,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6e5649
{
Step s(m,0x6e5649,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e56c4;
}
// guest 0x6e564f
{
Step s(m,0x6e564f,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e5651
{
Step s(m,0x6e5651,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e5655
{
Step s(m,0x6e5655,2);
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
// guest 0x6e5657
{
Step s(m,0x6e5657,5);
s.set_flag(512,less(s.reg(0,4),0xdcu,32));
s.set_flag(516,((s.reg(0,4)^0xdcu^(s.reg(0,4)-0xdcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xdcu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xdcu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e565c
{
Step s(m,0x6e565c,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e56c4;
}
// guest 0x6e565e
{
Step s(m,0x6e565e,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(8,4,t2);
s.retire();
}
// guest 0x6e5661
{
Step s(m,0x6e5661,3);
s.set_flag(512,less(s.reg(8,4),0x1u,32));
s.set_flag(516,((s.reg(8,4)^0x1u^(s.reg(8,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x1u,32));
s.put(8,4,sub(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e5664
{
Step s(m,0x6e5664,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5665
{
Step s(m,0x6e5665,7);
[[maybe_unused]] const Word t0=add(0x214u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e566c
{
Step s(m,0x6e566c,5);
[[maybe_unused]] const Word t0=0x8d35f8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5671
{
Step s(m,0x6e5671,2);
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
// guest 0x6e5673
{
Step s(m,0x6e5673,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5674
{
Step s(m,0x6e5674,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5675
{
Step s(m,0x6e5675,5);
return s.call(0x6e5590,0x724fe0,0x6e567a);
}
L6e567a:
// guest 0x6e567a
{
Step s(m,0x6e567a,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e567c
{
Step s(m,0x6e567c,3);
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
// guest 0x6e567f
{
Step s(m,0x6e567f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L6e5682:
// guest 0x6e5682
{
Step s(m,0x6e5682,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6e5684
{
Step s(m,0x6e5684,3);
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
// guest 0x6e5687
{
Step s(m,0x6e5687,2);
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
// guest 0x6e5689
{
Step s(m,0x6e5689,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5682;
}
// guest 0x6e568b
{
Step s(m,0x6e568b,2);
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
// guest 0x6e568d
{
Step s(m,0x6e568d,3);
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
// guest 0x6e5690
{
Step s(m,0x6e5690,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e5692
{
Step s(m,0x6e5692,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,0x0u,32));
s.set_flag(516,((t3^0x0u^(t3-0x0u))>>4)&1);
s.set_flag(523,sborrow(t3,0x0u,32));
[[maybe_unused]] const Word t6=sub(t3,0x0u,32);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x6e5696
{
Step s(m,0x6e5696,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6e5646;
}
// guest 0x6e5698
{
Step s(m,0x6e5698,2);
s.retire();
goto L6e56c4;
}
L6e569a:
// guest 0x6e569a
{
Step s(m,0x6e569a,7);
[[maybe_unused]] const Word t0=add(0x210u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e56a1
{
Step s(m,0x6e56a1,5);
[[maybe_unused]] const Word t0=0x8d35ecu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56a6
{
Step s(m,0x6e56a6,2);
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
// guest 0x6e56a8
{
Step s(m,0x6e56a8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56a9
{
Step s(m,0x6e56a9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56aa
{
Step s(m,0x6e56aa,5);
return s.call(0x6e5590,0x724fe0,0x6e56af);
}
L6e56af:
// guest 0x6e56af
{
Step s(m,0x6e56af,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e56b1
{
Step s(m,0x6e56b1,3);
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
// guest 0x6e56b4
{
Step s(m,0x6e56b4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L6e56b7:
// guest 0x6e56b7
{
Step s(m,0x6e56b7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6e56b9
{
Step s(m,0x6e56b9,3);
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
// guest 0x6e56bc
{
Step s(m,0x6e56bc,2);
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
// guest 0x6e56be
{
Step s(m,0x6e56be,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e56b7;
}
// guest 0x6e56c0
{
Step s(m,0x6e56c0,2);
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
// guest 0x6e56c2
{
Step s(m,0x6e56c2,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L6e56c4:
// guest 0x6e56c4
{
Step s(m,0x6e56c4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e56c8
{
Step s(m,0x6e56c8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56c9
{
Step s(m,0x6e56c9,7);
[[maybe_unused]] const Word t0=add(0x214u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e56d0
{
Step s(m,0x6e56d0,5);
[[maybe_unused]] const Word t0=0x8d35e4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56d5
{
Step s(m,0x6e56d5,2);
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
// guest 0x6e56d7
{
Step s(m,0x6e56d7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56d8
{
Step s(m,0x6e56d8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56d9
{
Step s(m,0x6e56d9,5);
return s.call(0x6e5590,0x724fe0,0x6e56de);
}
L6e56de:
// guest 0x6e56de
{
Step s(m,0x6e56de,3);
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
// guest 0x6e56e1
{
Step s(m,0x6e56e1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
L6e56e5:
// guest 0x6e56e5
{
Step s(m,0x6e56e5,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e56eb
{
Step s(m,0x6e56eb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56ec
{
Step s(m,0x6e56ec,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e56ed
{
Step s(m,0x6e56ed,5);
return s.call(0x6e5590,0x6e0f80,0x6e56f2);
}
L6e56f2:
// guest 0x6e56f2
{
Step s(m,0x6e56f2,3);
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
L6e56f5:
// guest 0x6e56f5
{
Step s(m,0x6e56f5,7);
[[maybe_unused]] const Word t0=add(0x210u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e56fc
{
Step s(m,0x6e56fc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e56fd
{
Step s(m,0x6e56fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e56fe
{
Step s(m,0x6e56fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e56ff
{
Step s(m,0x6e56ff,2);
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
// guest 0x6e5701
{
Step s(m,0x6e5701,5);
return s.call(0x6e5590,0x694b8e,0x6e5706);
}
L6e5706:
// guest 0x6e5706
{
Step s(m,0x6e5706,6);
s.set_flag(512,carry(s.reg(16,4),0x208u,32));
s.set_flag(516,((s.reg(16,4)^0x208u^(s.reg(16,4)+0x208u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x208u,32));
s.put(16,4,add(s.reg(16,4),0x208u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e570c
{
Step s(m,0x6e570c,1);
return s.ret(0);
}
}
Transfer fn_6e5920(Machine& m,u32 pc){
switch(pc){
case 0x6e5920:goto L6e5920;
case 0x6e593a:goto L6e593a;
case 0x6e5954:goto L6e5954;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5920:
// guest 0x6e5920
{
Step s(m,0x6e5920,5);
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
// guest 0x6e5925
{
Step s(m,0x6e5925,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5940;
}
// guest 0x6e5927
{
Step s(m,0x6e5927,5);
s.put(0,4,0x8abdd0u);
s.retire();
}
// guest 0x6e592c
{
Step s(m,0x6e592c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e592d
{
Step s(m,0x6e592d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e592e
{
Step s(m,0x6e592e,5);
[[maybe_unused]] const Word t0=0x8d36c0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5933
{
Step s(m,0x6e5933,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5934
{
Step s(m,0x6e5934,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5935
{
Step s(m,0x6e5935,5);
return s.call(0x6e5920,0x724fe0,0x6e593a);
}
L6e593a:
// guest 0x6e593a
{
Step s(m,0x6e593a,3);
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
// guest 0x6e593d
{
Step s(m,0x6e593d,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e593f
{
Step s(m,0x6e593f,1);
return s.ret(0);
}
L6e5940:
// guest 0x6e5940
{
Step s(m,0x6e5940,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5943
{
Step s(m,0x6e5943,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5946
{
Step s(m,0x6e5946,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5947
{
Step s(m,0x6e5947,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5948
{
Step s(m,0x6e5948,5);
[[maybe_unused]] const Word t0=0x8d36c0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e594d
{
Step s(m,0x6e594d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e594e
{
Step s(m,0x6e594e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e594f
{
Step s(m,0x6e594f,5);
return s.call(0x6e5920,0x724fe0,0x6e5954);
}
L6e5954:
// guest 0x6e5954
{
Step s(m,0x6e5954,3);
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
// guest 0x6e5957
{
Step s(m,0x6e5957,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e5959
{
Step s(m,0x6e5959,1);
return s.ret(0);
}
}
Transfer fn_6e5960(Machine& m,u32 pc){
switch(pc){
case 0x6e5960:goto L6e5960;
case 0x6e5975:goto L6e5975;
case 0x6e598f:goto L6e598f;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5960:
// guest 0x6e5960
{
Step s(m,0x6e5960,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5963
{
Step s(m,0x6e5963,5);
s.set_flag(512,less(s.reg(0,4),0xa1e4b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1e4b8u^(s.reg(0,4)-0xa1e4b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1e4b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1e4b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e5968
{
Step s(m,0x6e5968,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e597c;
}
// guest 0x6e596a
{
Step s(m,0x6e596a,5);
[[maybe_unused]] const Word t0=0xa1e4b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e596f
{
Step s(m,0x6e596f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5970
{
Step s(m,0x6e5970,5);
return s.call(0x6e5960,0x6d5670,0x6e5975);
}
L6e5975:
// guest 0x6e5975
{
Step s(m,0x6e5975,3);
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
// guest 0x6e5978
{
Step s(m,0x6e5978,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e597a
{
Step s(m,0x6e597a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e599c;
}
L6e597c:
// guest 0x6e597c
{
Step s(m,0x6e597c,6);
s.put(4,4,s.load(0xa18a34u,4));
s.retire();
}
// guest 0x6e5982
{
Step s(m,0x6e5982,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5984
{
Step s(m,0x6e5984,5);
[[maybe_unused]] const Word t0=0x8d36dcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5989
{
Step s(m,0x6e5989,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e598a
{
Step s(m,0x6e598a,5);
return s.call(0x6e5960,0x6e1970,0x6e598f);
}
L6e598f:
// guest 0x6e598f
{
Step s(m,0x6e598f,3);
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
// guest 0x6e5992
{
Step s(m,0x6e5992,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e5994
{
Step s(m,0x6e5994,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e599c;
}
// guest 0x6e5996
{
Step s(m,0x6e5996,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6e599b
{
Step s(m,0x6e599b,1);
return s.ret(0);
}
L6e599c:
// guest 0x6e599c
{
Step s(m,0x6e599c,2);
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
// guest 0x6e599e
{
Step s(m,0x6e599e,1);
return s.ret(0);
}
}
Transfer fn_6e5ad0(Machine& m,u32 pc){
switch(pc){
case 0x6e5ad0:goto L6e5ad0;
case 0x6e5aea:goto L6e5aea;
case 0x6e5b01:goto L6e5b01;
case 0x6e5b40:goto L6e5b40;
case 0x6e5b66:goto L6e5b66;
case 0x6e5b9f:goto L6e5b9f;
case 0x6e5bc8:goto L6e5bc8;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5ad0:
// guest 0x6e5ad0
{
Step s(m,0x6e5ad0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5ad1
{
Step s(m,0x6e5ad1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5ad5
{
Step s(m,0x6e5ad5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5ad8
{
Step s(m,0x6e5ad8,5);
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
// guest 0x6e5add
{
Step s(m,0x6e5add,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5b08;
}
// guest 0x6e5adf
{
Step s(m,0x6e5adf,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5ae4
{
Step s(m,0x6e5ae4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5ae5
{
Step s(m,0x6e5ae5,5);
return s.call(0x6e5ad0,0x6d5670,0x6e5aea);
}
L6e5aea:
// guest 0x6e5aea
{
Step s(m,0x6e5aea,3);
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
// guest 0x6e5aed
{
Step s(m,0x6e5aed,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e5aef
{
Step s(m,0x6e5aef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5b08;
}
// guest 0x6e5af1
{
Step s(m,0x6e5af1,5);
s.put(0,4,s.load(0xa18720u,4));
s.retire();
}
// guest 0x6e5af6
{
Step s(m,0x6e5af6,5);
[[maybe_unused]] const Word t0=0x8d1184u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5afb
{
Step s(m,0x6e5afb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5afc
{
Step s(m,0x6e5afc,5);
return s.call(0x6e5ad0,0x6e0f80,0x6e5b01);
}
L6e5b01:
// guest 0x6e5b01
{
Step s(m,0x6e5b01,3);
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
// guest 0x6e5b04
{
Step s(m,0x6e5b04,2);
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
// guest 0x6e5b06
{
Step s(m,0x6e5b06,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5b07
{
Step s(m,0x6e5b07,1);
return s.ret(0);
}
L6e5b08:
// guest 0x6e5b08
{
Step s(m,0x6e5b08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e5b0b
{
Step s(m,0x6e5b0b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5b0f
{
Step s(m,0x6e5b0f,2);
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
// guest 0x6e5b11
{
Step s(m,0x6e5b11,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5b6d;
}
// guest 0x6e5b13
{
Step s(m,0x6e5b13,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5b17
{
Step s(m,0x6e5b17,2);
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
// guest 0x6e5b19
{
Step s(m,0x6e5b19,5);
s.put(4,4,0x8a698fu);
s.retire();
}
// guest 0x6e5b1e
{
Step s(m,0x6e5b1e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5b47;
}
// guest 0x6e5b20
{
Step s(m,0x6e5b20,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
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
// guest 0x6e5b24
{
Step s(m,0x6e5b24,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5b2b;
}
// guest 0x6e5b26
{
Step s(m,0x6e5b26,5);
s.put(4,4,0x8d37e4u);
s.retire();
}
L6e5b2b:
// guest 0x6e5b2b
{
Step s(m,0x6e5b2b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b2c
{
Step s(m,0x6e5b2c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b2d
{
Step s(m,0x6e5b2d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b2e
{
Step s(m,0x6e5b2e,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e5b34
{
Step s(m,0x6e5b34,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b35
{
Step s(m,0x6e5b35,5);
[[maybe_unused]] const Word t0=0x8d37bcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b3a
{
Step s(m,0x6e5b3a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b3b
{
Step s(m,0x6e5b3b,5);
return s.call(0x6e5ad0,0x6e15d0,0x6e5b40);
}
L6e5b40:
// guest 0x6e5b40
{
Step s(m,0x6e5b40,3);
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
// guest 0x6e5b43
{
Step s(m,0x6e5b43,2);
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
// guest 0x6e5b45
{
Step s(m,0x6e5b45,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5b46
{
Step s(m,0x6e5b46,1);
return s.ret(0);
}
L6e5b47:
// guest 0x6e5b47
{
Step s(m,0x6e5b47,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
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
// guest 0x6e5b4b
{
Step s(m,0x6e5b4b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5b52;
}
// guest 0x6e5b4d
{
Step s(m,0x6e5b4d,5);
s.put(4,4,0x8d37e4u);
s.retire();
}
L6e5b52:
// guest 0x6e5b52
{
Step s(m,0x6e5b52,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b53
{
Step s(m,0x6e5b53,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e5b59
{
Step s(m,0x6e5b59,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b5a
{
Step s(m,0x6e5b5a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b5b
{
Step s(m,0x6e5b5b,5);
[[maybe_unused]] const Word t0=0x8d3784u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b60
{
Step s(m,0x6e5b60,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b61
{
Step s(m,0x6e5b61,5);
return s.call(0x6e5ad0,0x6e15d0,0x6e5b66);
}
L6e5b66:
// guest 0x6e5b66
{
Step s(m,0x6e5b66,3);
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
// guest 0x6e5b69
{
Step s(m,0x6e5b69,2);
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
// guest 0x6e5b6b
{
Step s(m,0x6e5b6b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5b6c
{
Step s(m,0x6e5b6c,1);
return s.ret(0);
}
L6e5b6d:
// guest 0x6e5b6d
{
Step s(m,0x6e5b6d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e5b71
{
Step s(m,0x6e5b71,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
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
// guest 0x6e5b73
{
Step s(m,0x6e5b73,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6e5bcf;
}
// guest 0x6e5b75
{
Step s(m,0x6e5b75,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5b79
{
Step s(m,0x6e5b79,2);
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
// guest 0x6e5b7b
{
Step s(m,0x6e5b7b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5ba6;
}
// guest 0x6e5b7d
{
Step s(m,0x6e5b7d,2);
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
// guest 0x6e5b7f
{
Step s(m,0x6e5b7f,5);
s.put(0,4,0x8a698fu);
s.retire();
}
// guest 0x6e5b84
{
Step s(m,0x6e5b84,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5b8b;
}
// guest 0x6e5b86
{
Step s(m,0x6e5b86,5);
s.put(0,4,0x8d3778u);
s.retire();
}
L6e5b8b:
// guest 0x6e5b8b
{
Step s(m,0x6e5b8b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b8c
{
Step s(m,0x6e5b8c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b8d
{
Step s(m,0x6e5b8d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b8e
{
Step s(m,0x6e5b8e,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e5b93
{
Step s(m,0x6e5b93,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b94
{
Step s(m,0x6e5b94,5);
[[maybe_unused]] const Word t0=0x8d37bcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b99
{
Step s(m,0x6e5b99,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5b9a
{
Step s(m,0x6e5b9a,5);
return s.call(0x6e5ad0,0x6e15d0,0x6e5b9f);
}
L6e5b9f:
// guest 0x6e5b9f
{
Step s(m,0x6e5b9f,3);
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
// guest 0x6e5ba2
{
Step s(m,0x6e5ba2,2);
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
// guest 0x6e5ba4
{
Step s(m,0x6e5ba4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5ba5
{
Step s(m,0x6e5ba5,1);
return s.ret(0);
}
L6e5ba6:
// guest 0x6e5ba6
{
Step s(m,0x6e5ba6,2);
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
// guest 0x6e5ba8
{
Step s(m,0x6e5ba8,5);
s.put(0,4,0x8a698fu);
s.retire();
}
// guest 0x6e5bad
{
Step s(m,0x6e5bad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5bb4;
}
// guest 0x6e5baf
{
Step s(m,0x6e5baf,5);
s.put(0,4,0x8d3778u);
s.retire();
}
L6e5bb4:
// guest 0x6e5bb4
{
Step s(m,0x6e5bb4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bb5
{
Step s(m,0x6e5bb5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bb6
{
Step s(m,0x6e5bb6,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e5bbc
{
Step s(m,0x6e5bbc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bbd
{
Step s(m,0x6e5bbd,5);
[[maybe_unused]] const Word t0=0x8d3784u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bc2
{
Step s(m,0x6e5bc2,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bc3
{
Step s(m,0x6e5bc3,5);
return s.call(0x6e5ad0,0x6e15d0,0x6e5bc8);
}
L6e5bc8:
// guest 0x6e5bc8
{
Step s(m,0x6e5bc8,3);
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
// guest 0x6e5bcb
{
Step s(m,0x6e5bcb,2);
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
// guest 0x6e5bcd
{
Step s(m,0x6e5bcd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5bce
{
Step s(m,0x6e5bce,1);
return s.ret(0);
}
L6e5bcf:
// guest 0x6e5bcf
{
Step s(m,0x6e5bcf,2);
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
// guest 0x6e5bd1
{
Step s(m,0x6e5bd1,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6e5bf3;
}
// guest 0x6e5bd3
{
Step s(m,0x6e5bd3,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e5bd7
{
Step s(m,0x6e5bd7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e5bda
{
Step s(m,0x6e5bda,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5bdb
{
Step s(m,0x6e5bdb,2);
s.retire();
goto L6e5be0;
}
L6e5be0:
// guest 0x6e5be0
{
Step s(m,0x6e5be0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x6e5be2
{
Step s(m,0x6e5be2,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5be5
{
Step s(m,0x6e5be5,3);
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
// guest 0x6e5be8
{
Step s(m,0x6e5be8,3);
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
// guest 0x6e5beb
{
Step s(m,0x6e5beb,3);
s.set_flag(512,less(s.reg(8,4),0x1u,32));
s.set_flag(516,((s.reg(8,4)^0x1u^(s.reg(8,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x1u,32));
s.put(8,4,sub(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e5bee
{
Step s(m,0x6e5bee,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x6e5bf0
{
Step s(m,0x6e5bf0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5be0;
}
// guest 0x6e5bf2
{
Step s(m,0x6e5bf2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L6e5bf3:
// guest 0x6e5bf3
{
Step s(m,0x6e5bf3,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6e5bf8
{
Step s(m,0x6e5bf8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e5bf9
{
Step s(m,0x6e5bf9,1);
return s.ret(0);
}
}
Transfer fn_6e5c00(Machine& m,u32 pc){
switch(pc){
case 0x6e5c00:goto L6e5c00;
case 0x6e5c26:goto L6e5c26;
case 0x6e5c32:goto L6e5c32;
case 0x6e5c4f:goto L6e5c4f;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e5c00:
// guest 0x6e5c00
{
Step s(m,0x6e5c00,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5c04
{
Step s(m,0x6e5c04,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e5c06
{
Step s(m,0x6e5c06,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e5c0e;
}
L6e5c08:
// guest 0x6e5c08
{
Step s(m,0x6e5c08,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6e5c0d
{
Step s(m,0x6e5c0d,1);
return s.ret(0);
}
L6e5c0e:
// guest 0x6e5c0e
{
Step s(m,0x6e5c0e,7);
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
// guest 0x6e5c15
{
Step s(m,0x6e5c15,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5c2c;
}
// guest 0x6e5c17
{
Step s(m,0x6e5c17,5);
[[maybe_unused]] const Word t0=0x6e0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c1c
{
Step s(m,0x6e5c1c,5);
[[maybe_unused]] const Word t0=0x8d3814u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c21
{
Step s(m,0x6e5c21,5);
return s.call(0x6e5c00,0x6e1dc0,0x6e5c26);
}
L6e5c26:
// guest 0x6e5c26
{
Step s(m,0x6e5c26,3);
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
// guest 0x6e5c29
{
Step s(m,0x6e5c29,2);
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
// guest 0x6e5c2b
{
Step s(m,0x6e5c2b,1);
return s.ret(0);
}
L6e5c2c:
// guest 0x6e5c2c
{
Step s(m,0x6e5c2c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c2d
{
Step s(m,0x6e5c2d,5);
return s.call(0x6e5c00,0x6fcf20,0x6e5c32);
}
L6e5c32:
// guest 0x6e5c32
{
Step s(m,0x6e5c32,3);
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
// guest 0x6e5c35
{
Step s(m,0x6e5c35,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e5c37
{
Step s(m,0x6e5c37,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e5c08;
}
// guest 0x6e5c39
{
Step s(m,0x6e5c39,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e5c3d
{
Step s(m,0x6e5c3d,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6e5c43
{
Step s(m,0x6e5c43,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c44
{
Step s(m,0x6e5c44,5);
[[maybe_unused]] const Word t0=0x8d37f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c49
{
Step s(m,0x6e5c49,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e5c4a
{
Step s(m,0x6e5c4a,5);
return s.call(0x6e5c00,0x6e15d0,0x6e5c4f);
}
L6e5c4f:
// guest 0x6e5c4f
{
Step s(m,0x6e5c4f,3);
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
// guest 0x6e5c52
{
Step s(m,0x6e5c52,2);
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
// guest 0x6e5c54
{
Step s(m,0x6e5c54,1);
return s.ret(0);
}
}
Transfer fn_6e6e70(Machine& m,u32 pc){
switch(pc){
case 0x6e6e70:goto L6e6e70;
case 0x6e6eb6:goto L6e6eb6;
case 0x6e6ef1:goto L6e6ef1;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e6e70:
// guest 0x6e6e70
{
Step s(m,0x6e6e70,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6e71
{
Step s(m,0x6e6e71,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e6e75
{
Step s(m,0x6e6e75,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e6e77
{
Step s(m,0x6e6e77,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x28u,8));
s.set_flag(516,((t1^0x28u^(t1-0x28u))>>4)&1);
s.set_flag(523,sborrow(t1,0x28u,8));
[[maybe_unused]] const Word t4=sub(t1,0x28u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6e6e7a
{
Step s(m,0x6e6e7a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e6e7e
{
Step s(m,0x6e6e7e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e6eca;
}
// guest 0x6e6e80
{
Step s(m,0x6e6e80,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6e84
{
Step s(m,0x6e6e84,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e6e88
{
Step s(m,0x6e6e88,3);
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
// guest 0x6e6e8b
{
Step s(m,0x6e6e8b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e6e8f
{
Step s(m,0x6e6e8f,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e6e93
{
Step s(m,0x6e6e93,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6e94
{
Step s(m,0x6e6e94,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e6e98
{
Step s(m,0x6e6e98,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6e9a
{
Step s(m,0x6e6e9a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6e9b
{
Step s(m,0x6e6e9b,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6e9f
{
Step s(m,0x6e6e9f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ea0
{
Step s(m,0x6e6ea0,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e6ea4
{
Step s(m,0x6e6ea4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ea5
{
Step s(m,0x6e6ea5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ea6
{
Step s(m,0x6e6ea6,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6eaa
{
Step s(m,0x6e6eaa,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6eab
{
Step s(m,0x6e6eab,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e6eaf
{
Step s(m,0x6e6eaf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6eb0
{
Step s(m,0x6e6eb0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6eb1
{
Step s(m,0x6e6eb1,5);
return s.call(0x6e6e70,0x6e5710,0x6e6eb6);
}
L6e6eb6:
// guest 0x6e6eb6
{
Step s(m,0x6e6eb6,3);
s.set_flag(512,carry(s.reg(16,4),0x24u,32));
s.set_flag(516,((s.reg(16,4)^0x24u^(s.reg(16,4)+0x24u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x24u,32));
s.put(16,4,add(s.reg(16,4),0x24u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e6eb9
{
Step s(m,0x6e6eb9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e6ebb
{
Step s(m,0x6e6ebb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e6ec8;
}
// guest 0x6e6ebd
{
Step s(m,0x6e6ebd,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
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
L6e6ec2:
// guest 0x6e6ec2
{
Step s(m,0x6e6ec2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6ec6
{
Step s(m,0x6e6ec6,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
L6e6ec8:
// guest 0x6e6ec8
{
Step s(m,0x6e6ec8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e6ec9
{
Step s(m,0x6e6ec9,1);
return s.ret(0);
}
L6e6eca:
// guest 0x6e6eca
{
Step s(m,0x6e6eca,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e6ece
{
Step s(m,0x6e6ece,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e6ed2
{
Step s(m,0x6e6ed2,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6ed6
{
Step s(m,0x6e6ed6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ed7
{
Step s(m,0x6e6ed7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e6edb
{
Step s(m,0x6e6edb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6edc
{
Step s(m,0x6e6edc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6edd
{
Step s(m,0x6e6edd,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e6ee1
{
Step s(m,0x6e6ee1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ee2
{
Step s(m,0x6e6ee2,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e6ee6
{
Step s(m,0x6e6ee6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6ee7
{
Step s(m,0x6e6ee7,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e6eeb
{
Step s(m,0x6e6eeb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e6eec
{
Step s(m,0x6e6eec,5);
return s.call(0x6e6e70,0x6e5c60,0x6e6ef1);
}
L6e6ef1:
// guest 0x6e6ef1
{
Step s(m,0x6e6ef1,3);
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
// guest 0x6e6ef4
{
Step s(m,0x6e6ef4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e6ef6
{
Step s(m,0x6e6ef6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e6ec2;
}
// guest 0x6e6ef8
{
Step s(m,0x6e6ef8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e6efc
{
Step s(m,0x6e6efc,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x6e6f02
{
Step s(m,0x6e6f02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e6f03
{
Step s(m,0x6e6f03,1);
return s.ret(0);
}
}
Transfer fn_6e7b00(Machine& m,u32 pc){
switch(pc){
case 0x6e7b00:goto L6e7b00;
case 0x6e7b1f:goto L6e7b1f;
case 0x6e7b43:goto L6e7b43;
case 0x6e7b72:goto L6e7b72;
case 0x6e7b87:goto L6e7b87;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7b00:
// guest 0x6e7b00
{
Step s(m,0x6e7b00,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b01
{
Step s(m,0x6e7b01,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b02
{
Step s(m,0x6e7b02,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7b06
{
Step s(m,0x6e7b06,2);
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
// guest 0x6e7b08
{
Step s(m,0x6e7b08,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b78;
}
// guest 0x6e7b0a
{
Step s(m,0x6e7b0a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7b0d
{
Step s(m,0x6e7b0d,5);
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
// guest 0x6e7b12
{
Step s(m,0x6e7b12,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b26;
}
// guest 0x6e7b14
{
Step s(m,0x6e7b14,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b19
{
Step s(m,0x6e7b19,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b1a
{
Step s(m,0x6e7b1a,5);
return s.call(0x6e7b00,0x6d5670,0x6e7b1f);
}
L6e7b1f:
// guest 0x6e7b1f
{
Step s(m,0x6e7b1f,3);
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
// guest 0x6e7b22
{
Step s(m,0x6e7b22,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7b24
{
Step s(m,0x6e7b24,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b78;
}
L6e7b26:
// guest 0x6e7b26
{
Step s(m,0x6e7b26,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7b2a
{
Step s(m,0x6e7b2a,2);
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
// guest 0x6e7b2c
{
Step s(m,0x6e7b2c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b4a;
}
// guest 0x6e7b2e
{
Step s(m,0x6e7b2e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7b31
{
Step s(m,0x6e7b31,5);
s.set_flag(512,less(s.reg(0,4),0xa1d1b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1d1b8u^(s.reg(0,4)-0xa1d1b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1d1b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1d1b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e7b36
{
Step s(m,0x6e7b36,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b4a;
}
// guest 0x6e7b38
{
Step s(m,0x6e7b38,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b3d
{
Step s(m,0x6e7b3d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b3e
{
Step s(m,0x6e7b3e,5);
return s.call(0x6e7b00,0x6d5670,0x6e7b43);
}
L6e7b43:
// guest 0x6e7b43
{
Step s(m,0x6e7b43,3);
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
// guest 0x6e7b46
{
Step s(m,0x6e7b46,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7b48
{
Step s(m,0x6e7b48,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b78;
}
L6e7b4a:
// guest 0x6e7b4a
{
Step s(m,0x6e7b4a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7b4e
{
Step s(m,0x6e7b4e,2);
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
// guest 0x6e7b50
{
Step s(m,0x6e7b50,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b78;
}
// guest 0x6e7b52
{
Step s(m,0x6e7b52,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7b56
{
Step s(m,0x6e7b56,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7b58
{
Step s(m,0x6e7b58,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7b78;
}
// guest 0x6e7b5a
{
Step s(m,0x6e7b5a,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b5c
{
Step s(m,0x6e7b5c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b5d
{
Step s(m,0x6e7b5d,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7b61
{
Step s(m,0x6e7b61,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b62
{
Step s(m,0x6e7b62,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7b66
{
Step s(m,0x6e7b66,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b67
{
Step s(m,0x6e7b67,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7b6b
{
Step s(m,0x6e7b6b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x6e7b6d
{
Step s(m,0x6e7b6d,5);
return s.call(0x6e7b00,0x6e6f10,0x6e7b72);
}
L6e7b72:
// guest 0x6e7b72
{
Step s(m,0x6e7b72,3);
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
// guest 0x6e7b75
{
Step s(m,0x6e7b75,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7b76
{
Step s(m,0x6e7b76,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7b77
{
Step s(m,0x6e7b77,1);
return s.ret(0);
}
L6e7b78:
// guest 0x6e7b78
{
Step s(m,0x6e7b78,5);
[[maybe_unused]] const Word t0=0x4dfu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b7d
{
Step s(m,0x6e7b7d,5);
[[maybe_unused]] const Word t0=0x8d3814u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b82
{
Step s(m,0x6e7b82,5);
return s.call(0x6e7b00,0x6e1dc0,0x6e7b87);
}
L6e7b87:
// guest 0x6e7b87
{
Step s(m,0x6e7b87,3);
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
// guest 0x6e7b8a
{
Step s(m,0x6e7b8a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7b8b
{
Step s(m,0x6e7b8b,2);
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
// guest 0x6e7b8d
{
Step s(m,0x6e7b8d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7b8e
{
Step s(m,0x6e7b8e,1);
return s.ret(0);
}
}
Transfer fn_6e7b90(Machine& m,u32 pc){
switch(pc){
case 0x6e7b90:goto L6e7b90;
case 0x6e7baf:goto L6e7baf;
case 0x6e7bd3:goto L6e7bd3;
case 0x6e7c02:goto L6e7c02;
case 0x6e7c17:goto L6e7c17;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7b90:
// guest 0x6e7b90
{
Step s(m,0x6e7b90,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b91
{
Step s(m,0x6e7b91,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7b92
{
Step s(m,0x6e7b92,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7b96
{
Step s(m,0x6e7b96,2);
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
// guest 0x6e7b98
{
Step s(m,0x6e7b98,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7c08;
}
// guest 0x6e7b9a
{
Step s(m,0x6e7b9a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7b9d
{
Step s(m,0x6e7b9d,5);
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
// guest 0x6e7ba2
{
Step s(m,0x6e7ba2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7bb6;
}
// guest 0x6e7ba4
{
Step s(m,0x6e7ba4,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7ba9
{
Step s(m,0x6e7ba9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7baa
{
Step s(m,0x6e7baa,5);
return s.call(0x6e7b90,0x6d5670,0x6e7baf);
}
L6e7baf:
// guest 0x6e7baf
{
Step s(m,0x6e7baf,3);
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
// guest 0x6e7bb2
{
Step s(m,0x6e7bb2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7bb4
{
Step s(m,0x6e7bb4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7c08;
}
L6e7bb6:
// guest 0x6e7bb6
{
Step s(m,0x6e7bb6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7bba
{
Step s(m,0x6e7bba,2);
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
// guest 0x6e7bbc
{
Step s(m,0x6e7bbc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7bda;
}
// guest 0x6e7bbe
{
Step s(m,0x6e7bbe,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7bc1
{
Step s(m,0x6e7bc1,5);
s.set_flag(512,less(s.reg(0,4),0xa1d1b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1d1b8u^(s.reg(0,4)-0xa1d1b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1d1b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1d1b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6e7bc6
{
Step s(m,0x6e7bc6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7bda;
}
// guest 0x6e7bc8
{
Step s(m,0x6e7bc8,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bcd
{
Step s(m,0x6e7bcd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bce
{
Step s(m,0x6e7bce,5);
return s.call(0x6e7b90,0x6d5670,0x6e7bd3);
}
L6e7bd3:
// guest 0x6e7bd3
{
Step s(m,0x6e7bd3,3);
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
// guest 0x6e7bd6
{
Step s(m,0x6e7bd6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7bd8
{
Step s(m,0x6e7bd8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7c08;
}
L6e7bda:
// guest 0x6e7bda
{
Step s(m,0x6e7bda,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7bde
{
Step s(m,0x6e7bde,2);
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
// guest 0x6e7be0
{
Step s(m,0x6e7be0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7c08;
}
// guest 0x6e7be2
{
Step s(m,0x6e7be2,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e7be6
{
Step s(m,0x6e7be6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7be8
{
Step s(m,0x6e7be8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7c08;
}
// guest 0x6e7bea
{
Step s(m,0x6e7bea,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bec
{
Step s(m,0x6e7bec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bed
{
Step s(m,0x6e7bed,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7bf1
{
Step s(m,0x6e7bf1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bf2
{
Step s(m,0x6e7bf2,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7bf6
{
Step s(m,0x6e7bf6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7bf7
{
Step s(m,0x6e7bf7,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7bfb
{
Step s(m,0x6e7bfb,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x6e7bfd
{
Step s(m,0x6e7bfd,5);
return s.call(0x6e7b90,0x6e6f10,0x6e7c02);
}
L6e7c02:
// guest 0x6e7c02
{
Step s(m,0x6e7c02,3);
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
// guest 0x6e7c05
{
Step s(m,0x6e7c05,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7c06
{
Step s(m,0x6e7c06,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7c07
{
Step s(m,0x6e7c07,1);
return s.ret(0);
}
L6e7c08:
// guest 0x6e7c08
{
Step s(m,0x6e7c08,5);
[[maybe_unused]] const Word t0=0x4f7u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c0d
{
Step s(m,0x6e7c0d,5);
[[maybe_unused]] const Word t0=0x8d3814u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c12
{
Step s(m,0x6e7c12,5);
return s.call(0x6e7b90,0x6e1dc0,0x6e7c17);
}
L6e7c17:
// guest 0x6e7c17
{
Step s(m,0x6e7c17,3);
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
// guest 0x6e7c1a
{
Step s(m,0x6e7c1a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e7c1b
{
Step s(m,0x6e7c1b,2);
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
// guest 0x6e7c1d
{
Step s(m,0x6e7c1d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e7c1e
{
Step s(m,0x6e7c1e,1);
return s.ret(0);
}
}
Transfer fn_6e7c20(Machine& m,u32 pc){
switch(pc){
case 0x6e7c20:goto L6e7c20;
case 0x6e7c3d:goto L6e7c3d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7c20:
// guest 0x6e7c20
{
Step s(m,0x6e7c20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c21
{
Step s(m,0x6e7c21,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c25
{
Step s(m,0x6e7c25,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c27
{
Step s(m,0x6e7c27,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e7c2b
{
Step s(m,0x6e7c2b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c2c
{
Step s(m,0x6e7c2c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c30
{
Step s(m,0x6e7c30,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7c34
{
Step s(m,0x6e7c34,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7c38
{
Step s(m,0x6e7c38,5);
return s.call(0x6e7c20,0x6e7660,0x6e7c3d);
}
L6e7c3d:
// guest 0x6e7c3d
{
Step s(m,0x6e7c3d,3);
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
// guest 0x6e7c40
{
Step s(m,0x6e7c40,1);
return s.ret(0);
}
}
Transfer fn_6e7c50(Machine& m,u32 pc){
switch(pc){
case 0x6e7c50:goto L6e7c50;
case 0x6e7c6d:goto L6e7c6d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7c50:
// guest 0x6e7c50
{
Step s(m,0x6e7c50,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c51
{
Step s(m,0x6e7c51,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c55
{
Step s(m,0x6e7c55,2);
[[maybe_unused]] const Word t0=0x3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c57
{
Step s(m,0x6e7c57,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e7c5b
{
Step s(m,0x6e7c5b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c5c
{
Step s(m,0x6e7c5c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c60
{
Step s(m,0x6e7c60,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7c64
{
Step s(m,0x6e7c64,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7c68
{
Step s(m,0x6e7c68,5);
return s.call(0x6e7c50,0x6e7660,0x6e7c6d);
}
L6e7c6d:
// guest 0x6e7c6d
{
Step s(m,0x6e7c6d,3);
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
// guest 0x6e7c70
{
Step s(m,0x6e7c70,1);
return s.ret(0);
}
}
Transfer fn_6e7c80(Machine& m,u32 pc){
switch(pc){
case 0x6e7c80:goto L6e7c80;
case 0x6e7c9d:goto L6e7c9d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7c80:
// guest 0x6e7c80
{
Step s(m,0x6e7c80,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c81
{
Step s(m,0x6e7c81,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c85
{
Step s(m,0x6e7c85,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c87
{
Step s(m,0x6e7c87,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e7c8b
{
Step s(m,0x6e7c8b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7c8c
{
Step s(m,0x6e7c8c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7c90
{
Step s(m,0x6e7c90,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7c94
{
Step s(m,0x6e7c94,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7c98
{
Step s(m,0x6e7c98,5);
return s.call(0x6e7c80,0x6e7660,0x6e7c9d);
}
L6e7c9d:
// guest 0x6e7c9d
{
Step s(m,0x6e7c9d,3);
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
// guest 0x6e7ca0
{
Step s(m,0x6e7ca0,1);
return s.ret(0);
}
}
Transfer fn_6e7cb0(Machine& m,u32 pc){
switch(pc){
case 0x6e7cb0:goto L6e7cb0;
case 0x6e7ccd:goto L6e7ccd;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7cb0:
// guest 0x6e7cb0
{
Step s(m,0x6e7cb0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cb1
{
Step s(m,0x6e7cb1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7cb5
{
Step s(m,0x6e7cb5,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cb7
{
Step s(m,0x6e7cb7,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e7cbb
{
Step s(m,0x6e7cbb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cbc
{
Step s(m,0x6e7cbc,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7cc0
{
Step s(m,0x6e7cc0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7cc4
{
Step s(m,0x6e7cc4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6e7cc8
{
Step s(m,0x6e7cc8,5);
return s.call(0x6e7cb0,0x6e7660,0x6e7ccd);
}
L6e7ccd:
// guest 0x6e7ccd
{
Step s(m,0x6e7ccd,3);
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
// guest 0x6e7cd0
{
Step s(m,0x6e7cd0,1);
return s.ret(0);
}
}
Transfer fn_6e7ce0(Machine& m,u32 pc){
switch(pc){
case 0x6e7ce0:goto L6e7ce0;
case 0x6e7cff:goto L6e7cff;
case 0x6e7d09:goto L6e7d09;
case 0x6e7d1b:goto L6e7d1b;
case 0x6e7d3d:goto L6e7d3d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7ce0:
// guest 0x6e7ce0
{
Step s(m,0x6e7ce0,5);
s.put(0,4,s.load(0xa6c620u,4));
s.retire();
}
// guest 0x6e7ce5
{
Step s(m,0x6e7ce5,3);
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
// guest 0x6e7ce8
{
Step s(m,0x6e7ce8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7cea
{
Step s(m,0x6e7cea,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e7d45;
}
// guest 0x6e7cec
{
Step s(m,0x6e7cec,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x6e7cef
{
Step s(m,0x6e7cef,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cf0
{
Step s(m,0x6e7cf0,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6e7cf4
{
Step s(m,0x6e7cf4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cf5
{
Step s(m,0x6e7cf5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6e7cf9
{
Step s(m,0x6e7cf9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7cfa
{
Step s(m,0x6e7cfa,5);
return s.call(0x6e7ce0,0x6e1130,0x6e7cff);
}
L6e7cff:
// guest 0x6e7cff
{
Step s(m,0x6e7cff,5);
[[maybe_unused]] const Word t0=0x8ca540u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d04
{
Step s(m,0x6e7d04,5);
return s.call(0x6e7ce0,0x715dd0,0x6e7d09);
}
L6e7d09:
// guest 0x6e7d09
{
Step s(m,0x6e7d09,3);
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
// guest 0x6e7d0c
{
Step s(m,0x6e7d0c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7d0e
{
Step s(m,0x6e7d0e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7d2a;
}
// guest 0x6e7d10
{
Step s(m,0x6e7d10,5);
[[maybe_unused]] const Word t0=0x8d2038u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d15
{
Step s(m,0x6e7d15,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d16
{
Step s(m,0x6e7d16,5);
return s.call(0x6e7ce0,0x6fd8b0,0x6e7d1b);
}
L6e7d1b:
// guest 0x6e7d1b
{
Step s(m,0x6e7d1b,3);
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
// guest 0x6e7d1e
{
Step s(m,0x6e7d1e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e7d20
{
Step s(m,0x6e7d20,5);
s.store(0xa6c620u,4,s.reg(0,4));
s.retire();
}
// guest 0x6e7d25
{
Step s(m,0x6e7d25,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e7d2a;
}
// guest 0x6e7d27
{
Step s(m,0x6e7d27,3);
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
L6e7d2a:
// guest 0x6e7d2a
{
Step s(m,0x6e7d2a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e7d2d
{
Step s(m,0x6e7d2d,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e7d31
{
Step s(m,0x6e7d31,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e7d35
{
Step s(m,0x6e7d35,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d36
{
Step s(m,0x6e7d36,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d37
{
Step s(m,0x6e7d37,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e7d38
{
Step s(m,0x6e7d38,5);
return s.call(0x6e7ce0,0x6e0e00,0x6e7d3d);
}
L6e7d3d:
// guest 0x6e7d3d
{
Step s(m,0x6e7d3d,5);
s.put(0,4,s.load(0xa6c620u,4));
s.retire();
}
// guest 0x6e7d42
{
Step s(m,0x6e7d42,3);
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
L6e7d45:
// guest 0x6e7d45
{
Step s(m,0x6e7d45,3);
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
// guest 0x6e7d48
{
Step s(m,0x6e7d48,1);
return s.ret(0);
}
}
Transfer fn_6e7d50(Machine& m,u32 pc){
switch(pc){
case 0x6e7d50:goto L6e7d50;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7d50:
// guest 0x6e7d50
{
Step s(m,0x6e7d50,5);
s.put(0,4,s.load(0xa6c624u,4));
s.retire();
}
// guest 0x6e7d55
{
Step s(m,0x6e7d55,1);
return s.ret(0);
}
}
Transfer fn_6e7d60(Machine& m,u32 pc){
switch(pc){
case 0x6e7d60:goto L6e7d60;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e7d60:
// guest 0x6e7d60
{
Step s(m,0x6e7d60,5);
s.put(0,4,s.load(0xa191f4u,4));
s.retire();
}
// guest 0x6e7d65
{
Step s(m,0x6e7d65,1);
return s.ret(0);
}
}
Transfer fn_6e9040(Machine& m,u32 pc){
switch(pc){
case 0x6e9040:goto L6e9040;
case 0x6e9049:goto L6e9049;
case 0x6e906d:goto L6e906d;
case 0x6e908d:goto L6e908d;
case 0x6e9098:goto L6e9098;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e9040:
// guest 0x6e9040
{
Step s(m,0x6e9040,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9041
{
Step s(m,0x6e9041,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9042
{
Step s(m,0x6e9042,2);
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
// guest 0x6e9044
{
Step s(m,0x6e9044,5);
return s.call(0x6e9040,0x740cc0,0x6e9049);
}
L6e9049:
// guest 0x6e9049
{
Step s(m,0x6e9049,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6e904b
{
Step s(m,0x6e904b,2);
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
// guest 0x6e904d
{
Step s(m,0x6e904d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e9052;
}
// guest 0x6e904f
{
Step s(m,0x6e904f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e9050
{
Step s(m,0x6e9050,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e9051
{
Step s(m,0x6e9051,1);
return s.ret(0);
}
L6e9052:
// guest 0x6e9052
{
Step s(m,0x6e9052,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e9056
{
Step s(m,0x6e9056,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e905a
{
Step s(m,0x6e905a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e905b
{
Step s(m,0x6e905b,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e905f
{
Step s(m,0x6e905f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9060
{
Step s(m,0x6e9060,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9061
{
Step s(m,0x6e9061,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9062
{
Step s(m,0x6e9062,5);
[[maybe_unused]] const Word t0=0x8d3f0cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9067
{
Step s(m,0x6e9067,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9068
{
Step s(m,0x6e9068,5);
return s.call(0x6e9040,0x6e8ac0,0x6e906d);
}
L6e906d:
// guest 0x6e906d
{
Step s(m,0x6e906d,3);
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
// guest 0x6e9070
{
Step s(m,0x6e9070,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e9072
{
Step s(m,0x6e9072,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e9092;
}
// guest 0x6e9074
{
Step s(m,0x6e9074,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e9078
{
Step s(m,0x6e9078,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e907c
{
Step s(m,0x6e907c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e907d
{
Step s(m,0x6e907d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e907e
{
Step s(m,0x6e907e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e907f
{
Step s(m,0x6e907f,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e9081
{
Step s(m,0x6e9081,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x6e9083
{
Step s(m,0x6e9083,5);
s.put(8,4,0x8d3f0cu);
s.retire();
}
// guest 0x6e9088
{
Step s(m,0x6e9088,5);
return s.call(0x6e9040,0x6e83e0,0x6e908d);
}
L6e908d:
// guest 0x6e908d
{
Step s(m,0x6e908d,3);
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
// guest 0x6e9090
{
Step s(m,0x6e9090,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
L6e9092:
// guest 0x6e9092
{
Step s(m,0x6e9092,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9093
{
Step s(m,0x6e9093,5);
return s.call(0x6e9040,0x740d60,0x6e9098);
}
L6e9098:
// guest 0x6e9098
{
Step s(m,0x6e9098,3);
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
// guest 0x6e909b
{
Step s(m,0x6e909b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e909c
{
Step s(m,0x6e909c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e909d
{
Step s(m,0x6e909d,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x6e909f
{
Step s(m,0x6e909f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e90a0
{
Step s(m,0x6e90a0,1);
return s.ret(0);
}
}
Transfer fn_6e9140(Machine& m,u32 pc){
switch(pc){
case 0x6e9140:goto L6e9140;
case 0x6e9146:goto L6e9146;
case 0x6e916a:goto L6e916a;
case 0x6e9177:goto L6e9177;
case 0x6e9192:goto L6e9192;
case 0x6e919a:goto L6e919a;
case 0x6e91ac:goto L6e91ac;
case 0x6e91b4:goto L6e91b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e9140:
// guest 0x6e9140
{
Step s(m,0x6e9140,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9141
{
Step s(m,0x6e9141,5);
return s.call(0x6e9140,0x740cc0,0x6e9146);
}
L6e9146:
// guest 0x6e9146
{
Step s(m,0x6e9146,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6e9148
{
Step s(m,0x6e9148,2);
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
// guest 0x6e914a
{
Step s(m,0x6e914a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e914e;
}
// guest 0x6e914c
{
Step s(m,0x6e914c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e914d
{
Step s(m,0x6e914d,1);
return s.ret(0);
}
L6e914e:
// guest 0x6e914e
{
Step s(m,0x6e914e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6e9152
{
Step s(m,0x6e9152,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e9156
{
Step s(m,0x6e9156,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9157
{
Step s(m,0x6e9157,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6e915b
{
Step s(m,0x6e915b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e915c
{
Step s(m,0x6e915c,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6e9160
{
Step s(m,0x6e9160,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9161
{
Step s(m,0x6e9161,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9162
{
Step s(m,0x6e9162,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9163
{
Step s(m,0x6e9163,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9164
{
Step s(m,0x6e9164,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9165
{
Step s(m,0x6e9165,5);
return s.call(0x6e9140,0x6e8ac0,0x6e916a);
}
L6e916a:
// guest 0x6e916a
{
Step s(m,0x6e916a,3);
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
// guest 0x6e916d
{
Step s(m,0x6e916d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e916f
{
Step s(m,0x6e916f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e9180;
}
// guest 0x6e9171
{
Step s(m,0x6e9171,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9172
{
Step s(m,0x6e9172,5);
return s.call(0x6e9140,0x740d60,0x6e9177);
}
L6e9177:
// guest 0x6e9177
{
Step s(m,0x6e9177,3);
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
// guest 0x6e917a
{
Step s(m,0x6e917a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e917b
{
Step s(m,0x6e917b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e917c
{
Step s(m,0x6e917c,2);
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
// guest 0x6e917e
{
Step s(m,0x6e917e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e917f
{
Step s(m,0x6e917f,1);
return s.ret(0);
}
L6e9180:
// guest 0x6e9180
{
Step s(m,0x6e9180,2);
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
// guest 0x6e9182
{
Step s(m,0x6e9182,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e91a3;
}
// guest 0x6e9184
{
Step s(m,0x6e9184,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(28,4),4);
[[maybe_unused]] const Word t3=bit_and(t2,0x400u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6e918a
{
Step s(m,0x6e918a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e91a3;
}
// guest 0x6e918c
{
Step s(m,0x6e918c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e918d
{
Step s(m,0x6e918d,5);
return s.call(0x6e9140,0x747320,0x6e9192);
}
L6e9192:
// guest 0x6e9192
{
Step s(m,0x6e9192,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9193
{
Step s(m,0x6e9193,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x6e9195
{
Step s(m,0x6e9195,5);
return s.call(0x6e9140,0x740d60,0x6e919a);
}
L6e919a:
// guest 0x6e919a
{
Step s(m,0x6e919a,3);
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
// guest 0x6e919d
{
Step s(m,0x6e919d,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6e919f
{
Step s(m,0x6e919f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e91a0
{
Step s(m,0x6e91a0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e91a1
{
Step s(m,0x6e91a1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e91a2
{
Step s(m,0x6e91a2,1);
return s.ret(0);
}
L6e91a3:
// guest 0x6e91a3
{
Step s(m,0x6e91a3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91a4
{
Step s(m,0x6e91a4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91a5
{
Step s(m,0x6e91a5,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91a6
{
Step s(m,0x6e91a6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91a7
{
Step s(m,0x6e91a7,5);
return s.call(0x6e9140,0x72e790,0x6e91ac);
}
L6e91ac:
// guest 0x6e91ac
{
Step s(m,0x6e91ac,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91ad
{
Step s(m,0x6e91ad,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x6e91af
{
Step s(m,0x6e91af,5);
return s.call(0x6e9140,0x740d60,0x6e91b4);
}
L6e91b4:
// guest 0x6e91b4
{
Step s(m,0x6e91b4,3);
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
// guest 0x6e91b7
{
Step s(m,0x6e91b7,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6e91b9
{
Step s(m,0x6e91b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e91ba
{
Step s(m,0x6e91ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e91bb
{
Step s(m,0x6e91bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e91bc
{
Step s(m,0x6e91bc,1);
return s.ret(0);
}
}
Transfer fn_6e91c0(Machine& m,u32 pc){
switch(pc){
case 0x6e91c0:goto L6e91c0;
case 0x6e91c9:goto L6e91c9;
case 0x6e91f7:goto L6e91f7;
case 0x6e920a:goto L6e920a;
case 0x6e9212:goto L6e9212;
case 0x6e921f:goto L6e921f;
case 0x6e9235:goto L6e9235;
case 0x6e923b:goto L6e923b;
case 0x6e9251:goto L6e9251;
case 0x6e9259:goto L6e9259;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e91c0:
// guest 0x6e91c0
{
Step s(m,0x6e91c0,3);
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
// guest 0x6e91c3
{
Step s(m,0x6e91c3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91c4
{
Step s(m,0x6e91c4,5);
return s.call(0x6e91c0,0x740cc0,0x6e91c9);
}
L6e91c9:
// guest 0x6e91c9
{
Step s(m,0x6e91c9,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x6e91cb
{
Step s(m,0x6e91cb,2);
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
// guest 0x6e91cd
{
Step s(m,0x6e91cd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e91d4;
}
// guest 0x6e91cf
{
Step s(m,0x6e91cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e91d0
{
Step s(m,0x6e91d0,3);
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
// guest 0x6e91d3
{
Step s(m,0x6e91d3,1);
return s.ret(0);
}
L6e91d4:
// guest 0x6e91d4
{
Step s(m,0x6e91d4,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6e91d8
{
Step s(m,0x6e91d8,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6e91dc
{
Step s(m,0x6e91dc,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91dd
{
Step s(m,0x6e91dd,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91de
{
Step s(m,0x6e91de,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6e91e2
{
Step s(m,0x6e91e2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91e3
{
Step s(m,0x6e91e3,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91e5
{
Step s(m,0x6e91e5,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e91e9
{
Step s(m,0x6e91e9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91ea
{
Step s(m,0x6e91ea,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91eb
{
Step s(m,0x6e91eb,5);
[[maybe_unused]] const Word t0=0xa2ac58u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91f0
{
Step s(m,0x6e91f0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91f1
{
Step s(m,0x6e91f1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e91f2
{
Step s(m,0x6e91f2,5);
return s.call(0x6e91c0,0x740a90,0x6e91f7);
}
L6e91f7:
// guest 0x6e91f7
{
Step s(m,0x6e91f7,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6e91f9
{
Step s(m,0x6e91f9,3);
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
// guest 0x6e91fc
{
Step s(m,0x6e91fc,2);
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
// guest 0x6e91fe
{
Step s(m,0x6e91fe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6e922c;
}
// guest 0x6e9200
{
Step s(m,0x6e9200,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9201
{
Step s(m,0x6e9201,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9202
{
Step s(m,0x6e9202,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9204
{
Step s(m,0x6e9204,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9205
{
Step s(m,0x6e9205,5);
return s.call(0x6e91c0,0x7403e0,0x6e920a);
}
L6e920a:
// guest 0x6e920a
{
Step s(m,0x6e920a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e920b
{
Step s(m,0x6e920b,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x6e920d
{
Step s(m,0x6e920d,5);
return s.call(0x6e91c0,0x73b7f0,0x6e9212);
}
L6e9212:
// guest 0x6e9212
{
Step s(m,0x6e9212,3);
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
// guest 0x6e9215
{
Step s(m,0x6e9215,2);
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
// guest 0x6e9217
{
Step s(m,0x6e9217,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6e9248;
}
// guest 0x6e9219
{
Step s(m,0x6e9219,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e921a
{
Step s(m,0x6e921a,5);
return s.call(0x6e91c0,0x740d60,0x6e921f);
}
L6e921f:
// guest 0x6e921f
{
Step s(m,0x6e921f,3);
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
// guest 0x6e9222
{
Step s(m,0x6e9222,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e9223
{
Step s(m,0x6e9223,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e9224
{
Step s(m,0x6e9224,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e9225
{
Step s(m,0x6e9225,2);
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
// guest 0x6e9227
{
Step s(m,0x6e9227,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e9228
{
Step s(m,0x6e9228,3);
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
// guest 0x6e922b
{
Step s(m,0x6e922b,1);
return s.ret(0);
}
L6e922c:
// guest 0x6e922c
{
Step s(m,0x6e922c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6e9230
{
Step s(m,0x6e9230,5);
return s.call(0x6e91c0,0x6e8430,0x6e9235);
}
L6e9235:
// guest 0x6e9235
{
Step s(m,0x6e9235,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9236
{
Step s(m,0x6e9236,5);
return s.call(0x6e91c0,0x740d60,0x6e923b);
}
L6e923b:
// guest 0x6e923b
{
Step s(m,0x6e923b,3);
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
// guest 0x6e923e
{
Step s(m,0x6e923e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e923f
{
Step s(m,0x6e923f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e9240
{
Step s(m,0x6e9240,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e9241
{
Step s(m,0x6e9241,2);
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
// guest 0x6e9243
{
Step s(m,0x6e9243,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e9244
{
Step s(m,0x6e9244,3);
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
// guest 0x6e9247
{
Step s(m,0x6e9247,1);
return s.ret(0);
}
L6e9248:
// guest 0x6e9248
{
Step s(m,0x6e9248,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e924a
{
Step s(m,0x6e924a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e924b
{
Step s(m,0x6e924b,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e924c
{
Step s(m,0x6e924c,5);
return s.call(0x6e91c0,0x749820,0x6e9251);
}
L6e9251:
// guest 0x6e9251
{
Step s(m,0x6e9251,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9252
{
Step s(m,0x6e9252,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6e9254
{
Step s(m,0x6e9254,5);
return s.call(0x6e91c0,0x740d60,0x6e9259);
}
L6e9259:
// guest 0x6e9259
{
Step s(m,0x6e9259,3);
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
// guest 0x6e925c
{
Step s(m,0x6e925c,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6e925e
{
Step s(m,0x6e925e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6e925f
{
Step s(m,0x6e925f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6e9260
{
Step s(m,0x6e9260,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6e9261
{
Step s(m,0x6e9261,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6e9262
{
Step s(m,0x6e9262,3);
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
// guest 0x6e9265
{
Step s(m,0x6e9265,1);
return s.ret(0);
}
}
Transfer fn_6e9270(Machine& m,u32 pc){
switch(pc){
case 0x6e9270:goto L6e9270;
case 0x6e9277:goto L6e9277;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e9270:
// guest 0x6e9270
{
Step s(m,0x6e9270,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9272
{
Step s(m,0x6e9272,5);
return s.call(0x6e9270,0x6e8d90,0x6e9277);
}
L6e9277:
// guest 0x6e9277
{
Step s(m,0x6e9277,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6e9278
{
Step s(m,0x6e9278,1);
return s.ret(0);
}
}
Transfer fn_6e9600(Machine& m,u32 pc){
switch(pc){
case 0x6e9600:goto L6e9600;
case 0x6e9607:goto L6e9607;
default: throw Fault{Stop::unknown_pc,pc};
}
L6e9600:
// guest 0x6e9600
{
Step s(m,0x6e9600,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6e9602
{
Step s(m,0x6e9602,5);
return s.call(0x6e9600,0x6e9350,0x6e9607);
}
L6e9607:
// guest 0x6e9607
{
Step s(m,0x6e9607,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6e9608
{
Step s(m,0x6e9608,1);
return s.ret(0);
}
}
Transfer fn_6ea190(Machine& m,u32 pc){
switch(pc){
case 0x6ea190:goto L6ea190;
case 0x6ea19f:goto L6ea19f;
case 0x6ea1d9:goto L6ea1d9;
case 0x6ea1f2:goto L6ea1f2;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea190:
// guest 0x6ea190
{
Step s(m,0x6ea190,3);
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
// guest 0x6ea193
{
Step s(m,0x6ea193,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea194
{
Step s(m,0x6ea194,2);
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
// guest 0x6ea196
{
Step s(m,0x6ea196,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea19a
{
Step s(m,0x6ea19a,5);
return s.call(0x6ea190,0x6e98a0,0x6ea19f);
}
L6ea19f:
// guest 0x6ea19f
{
Step s(m,0x6ea19f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea1a1
{
Step s(m,0x6ea1a1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea1a5
{
Step s(m,0x6ea1a5,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea1a9
{
Step s(m,0x6ea1a9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea1aa
{
Step s(m,0x6ea1aa,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea1b2;
}
// guest 0x6ea1ac
{
Step s(m,0x6ea1ac,2);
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
// guest 0x6ea1ae
{
Step s(m,0x6ea1ae,3);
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
// guest 0x6ea1b1
{
Step s(m,0x6ea1b1,1);
return s.ret(0);
}
L6ea1b2:
// guest 0x6ea1b2
{
Step s(m,0x6ea1b2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea1c4;
}
// guest 0x6ea1b4
{
Step s(m,0x6ea1b4,7);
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
// guest 0x6ea1bb
{
Step s(m,0x6ea1bb,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x6ea1c0
{
Step s(m,0x6ea1c0,3);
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
// guest 0x6ea1c3
{
Step s(m,0x6ea1c3,1);
return s.ret(0);
}
L6ea1c4:
// guest 0x6ea1c4
{
Step s(m,0x6ea1c4,3);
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
// guest 0x6ea1c7
{
Step s(m,0x6ea1c7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1c8
{
Step s(m,0x6ea1c8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea1e0;
}
// guest 0x6ea1ca
{
Step s(m,0x6ea1ca,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ea1ce
{
Step s(m,0x6ea1ce,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1cf
{
Step s(m,0x6ea1cf,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ea1d3
{
Step s(m,0x6ea1d3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1d4
{
Step s(m,0x6ea1d4,5);
return s.call(0x6ea190,0x6e9bd0,0x6ea1d9);
}
L6ea1d9:
// guest 0x6ea1d9
{
Step s(m,0x6ea1d9,3);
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
// guest 0x6ea1dc
{
Step s(m,0x6ea1dc,3);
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
// guest 0x6ea1df
{
Step s(m,0x6ea1df,1);
return s.ret(0);
}
L6ea1e0:
// guest 0x6ea1e0
{
Step s(m,0x6ea1e0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1e1
{
Step s(m,0x6ea1e1,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1e3
{
Step s(m,0x6ea1e3,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ea1e7
{
Step s(m,0x6ea1e7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1e8
{
Step s(m,0x6ea1e8,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ea1ec
{
Step s(m,0x6ea1ec,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea1ed
{
Step s(m,0x6ea1ed,5);
return s.call(0x6ea190,0x6ea0a0,0x6ea1f2);
}
L6ea1f2:
// guest 0x6ea1f2
{
Step s(m,0x6ea1f2,3);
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
// guest 0x6ea1f5
{
Step s(m,0x6ea1f5,3);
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
// guest 0x6ea1f8
{
Step s(m,0x6ea1f8,1);
return s.ret(0);
}
}
Transfer fn_6ea200(Machine& m,u32 pc){
switch(pc){
case 0x6ea200:goto L6ea200;
case 0x6ea211:goto L6ea211;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea200:
// guest 0x6ea200
{
Step s(m,0x6ea200,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea201
{
Step s(m,0x6ea201,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ea205
{
Step s(m,0x6ea205,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea206
{
Step s(m,0x6ea206,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea20a
{
Step s(m,0x6ea20a,2);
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
// guest 0x6ea20c
{
Step s(m,0x6ea20c,5);
return s.call(0x6ea200,0x6ea190,0x6ea211);
}
L6ea211:
// guest 0x6ea211
{
Step s(m,0x6ea211,3);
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
// guest 0x6ea214
{
Step s(m,0x6ea214,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea215
{
Step s(m,0x6ea215,1);
return s.ret(0);
}
}
Transfer fn_6ea220(Machine& m,u32 pc){
switch(pc){
case 0x6ea220:goto L6ea220;
case 0x6ea234:goto L6ea234;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea220:
// guest 0x6ea220
{
Step s(m,0x6ea220,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea221
{
Step s(m,0x6ea221,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ea225
{
Step s(m,0x6ea225,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea226
{
Step s(m,0x6ea226,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea22a
{
Step s(m,0x6ea22a,5);
s.put(24,4,0x1u);
s.retire();
}
// guest 0x6ea22f
{
Step s(m,0x6ea22f,5);
return s.call(0x6ea220,0x6ea190,0x6ea234);
}
L6ea234:
// guest 0x6ea234
{
Step s(m,0x6ea234,3);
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
// guest 0x6ea237
{
Step s(m,0x6ea237,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea238
{
Step s(m,0x6ea238,1);
return s.ret(0);
}
}
Transfer fn_6ea240(Machine& m,u32 pc){
switch(pc){
case 0x6ea240:goto L6ea240;
case 0x6ea251:goto L6ea251;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea240:
// guest 0x6ea240
{
Step s(m,0x6ea240,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea244
{
Step s(m,0x6ea244,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea245
{
Step s(m,0x6ea245,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea246
{
Step s(m,0x6ea246,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea24a
{
Step s(m,0x6ea24a,2);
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
// guest 0x6ea24c
{
Step s(m,0x6ea24c,5);
return s.call(0x6ea240,0x6ea190,0x6ea251);
}
L6ea251:
// guest 0x6ea251
{
Step s(m,0x6ea251,3);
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
// guest 0x6ea254
{
Step s(m,0x6ea254,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea255
{
Step s(m,0x6ea255,1);
return s.ret(0);
}
}
Transfer fn_6ea260(Machine& m,u32 pc){
switch(pc){
case 0x6ea260:goto L6ea260;
case 0x6ea274:goto L6ea274;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea260:
// guest 0x6ea260
{
Step s(m,0x6ea260,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea264
{
Step s(m,0x6ea264,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea265
{
Step s(m,0x6ea265,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea266
{
Step s(m,0x6ea266,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea26a
{
Step s(m,0x6ea26a,5);
s.put(24,4,0x1u);
s.retire();
}
// guest 0x6ea26f
{
Step s(m,0x6ea26f,5);
return s.call(0x6ea260,0x6ea190,0x6ea274);
}
L6ea274:
// guest 0x6ea274
{
Step s(m,0x6ea274,3);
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
// guest 0x6ea277
{
Step s(m,0x6ea277,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea278
{
Step s(m,0x6ea278,1);
return s.ret(0);
}
}
Transfer fn_6ea310(Machine& m,u32 pc){
switch(pc){
case 0x6ea310:goto L6ea310;
case 0x6ea32a:goto L6ea32a;
case 0x6ea336:goto L6ea336;
case 0x6ea347:goto L6ea347;
case 0x6ea353:goto L6ea353;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea310:
// guest 0x6ea310
{
Step s(m,0x6ea310,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea311
{
Step s(m,0x6ea311,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea315
{
Step s(m,0x6ea315,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea318
{
Step s(m,0x6ea318,5);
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
// guest 0x6ea31d
{
Step s(m,0x6ea31d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea33a;
}
// guest 0x6ea31f
{
Step s(m,0x6ea31f,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea324
{
Step s(m,0x6ea324,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea325
{
Step s(m,0x6ea325,5);
return s.call(0x6ea310,0x6d5670,0x6ea32a);
}
L6ea32a:
// guest 0x6ea32a
{
Step s(m,0x6ea32a,3);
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
// guest 0x6ea32d
{
Step s(m,0x6ea32d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea32f
{
Step s(m,0x6ea32f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea33a;
}
// guest 0x6ea331
{
Step s(m,0x6ea331,5);
return s.call(0x6ea310,0x6e11d0,0x6ea336);
}
L6ea336:
// guest 0x6ea336
{
Step s(m,0x6ea336,2);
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
// guest 0x6ea338
{
Step s(m,0x6ea338,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea339
{
Step s(m,0x6ea339,1);
return s.ret(0);
}
L6ea33a:
// guest 0x6ea33a
{
Step s(m,0x6ea33a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea33e
{
Step s(m,0x6ea33e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea340
{
Step s(m,0x6ea340,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea347;
}
// guest 0x6ea342
{
Step s(m,0x6ea342,5);
return s.call(0x6ea310,0x717c60,0x6ea347);
}
L6ea347:
// guest 0x6ea347
{
Step s(m,0x6ea347,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea34b
{
Step s(m,0x6ea34b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea34c
{
Step s(m,0x6ea34c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea34d
{
Step s(m,0x6ea34d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea34e
{
Step s(m,0x6ea34e,5);
return s.call(0x6ea310,0x74ee90,0x6ea353);
}
L6ea353:
// guest 0x6ea353
{
Step s(m,0x6ea353,3);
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
// guest 0x6ea356
{
Step s(m,0x6ea356,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea358
{
Step s(m,0x6ea358,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea35a;
}
L6ea35a:
// guest 0x6ea35a
{
Step s(m,0x6ea35a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea35b
{
Step s(m,0x6ea35b,1);
return s.ret(0);
}
}
Transfer fn_6ea360(Machine& m,u32 pc){
switch(pc){
case 0x6ea360:goto L6ea360;
case 0x6ea37a:goto L6ea37a;
case 0x6ea386:goto L6ea386;
case 0x6ea397:goto L6ea397;
case 0x6ea3a3:goto L6ea3a3;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea360:
// guest 0x6ea360
{
Step s(m,0x6ea360,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea361
{
Step s(m,0x6ea361,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea365
{
Step s(m,0x6ea365,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea368
{
Step s(m,0x6ea368,5);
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
// guest 0x6ea36d
{
Step s(m,0x6ea36d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea38a;
}
// guest 0x6ea36f
{
Step s(m,0x6ea36f,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea374
{
Step s(m,0x6ea374,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea375
{
Step s(m,0x6ea375,5);
return s.call(0x6ea360,0x6d5670,0x6ea37a);
}
L6ea37a:
// guest 0x6ea37a
{
Step s(m,0x6ea37a,3);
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
// guest 0x6ea37d
{
Step s(m,0x6ea37d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea37f
{
Step s(m,0x6ea37f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea38a;
}
// guest 0x6ea381
{
Step s(m,0x6ea381,5);
return s.call(0x6ea360,0x6e11d0,0x6ea386);
}
L6ea386:
// guest 0x6ea386
{
Step s(m,0x6ea386,2);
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
// guest 0x6ea388
{
Step s(m,0x6ea388,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea389
{
Step s(m,0x6ea389,1);
return s.ret(0);
}
L6ea38a:
// guest 0x6ea38a
{
Step s(m,0x6ea38a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea38e
{
Step s(m,0x6ea38e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea390
{
Step s(m,0x6ea390,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea397;
}
// guest 0x6ea392
{
Step s(m,0x6ea392,5);
return s.call(0x6ea360,0x717c60,0x6ea397);
}
L6ea397:
// guest 0x6ea397
{
Step s(m,0x6ea397,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea39b
{
Step s(m,0x6ea39b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea39c
{
Step s(m,0x6ea39c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea39d
{
Step s(m,0x6ea39d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea39e
{
Step s(m,0x6ea39e,5);
return s.call(0x6ea360,0x74ed80,0x6ea3a3);
}
L6ea3a3:
// guest 0x6ea3a3
{
Step s(m,0x6ea3a3,3);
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
// guest 0x6ea3a6
{
Step s(m,0x6ea3a6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea3a8
{
Step s(m,0x6ea3a8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea3aa;
}
L6ea3aa:
// guest 0x6ea3aa
{
Step s(m,0x6ea3aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea3ab
{
Step s(m,0x6ea3ab,1);
return s.ret(0);
}
}
Transfer fn_6ea420(Machine& m,u32 pc){
switch(pc){
case 0x6ea420:goto L6ea420;
case 0x6ea438:goto L6ea438;
case 0x6ea45a:goto L6ea45a;
case 0x6ea476:goto L6ea476;
case 0x6ea495:goto L6ea495;
case 0x6ea4a6:goto L6ea4a6;
case 0x6ea4f1:goto L6ea4f1;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea420:
// guest 0x6ea420
{
Step s(m,0x6ea420,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea421
{
Step s(m,0x6ea421,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea425
{
Step s(m,0x6ea425,2);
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
// guest 0x6ea427
{
Step s(m,0x6ea427,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea440;
}
// guest 0x6ea429
{
Step s(m,0x6ea429,5);
[[maybe_unused]] const Word t0=0x2e3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea42e
{
Step s(m,0x6ea42e,5);
[[maybe_unused]] const Word t0=0x8d487cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea433
{
Step s(m,0x6ea433,5);
return s.call(0x6ea420,0x6e1dc0,0x6ea438);
}
L6ea438:
// guest 0x6ea438
{
Step s(m,0x6ea438,3);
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
// guest 0x6ea43b
{
Step s(m,0x6ea43b,3);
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
// guest 0x6ea43e
{
Step s(m,0x6ea43e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea43f
{
Step s(m,0x6ea43f,1);
return s.ret(0);
}
L6ea440:
// guest 0x6ea440
{
Step s(m,0x6ea440,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea441
{
Step s(m,0x6ea441,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea445
{
Step s(m,0x6ea445,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea448
{
Step s(m,0x6ea448,5);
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
// guest 0x6ea44d
{
Step s(m,0x6ea44d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea4af;
}
// guest 0x6ea44f
{
Step s(m,0x6ea44f,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea454
{
Step s(m,0x6ea454,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea455
{
Step s(m,0x6ea455,5);
return s.call(0x6ea420,0x6d5670,0x6ea45a);
}
L6ea45a:
// guest 0x6ea45a
{
Step s(m,0x6ea45a,3);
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
// guest 0x6ea45d
{
Step s(m,0x6ea45d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea45f
{
Step s(m,0x6ea45f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea4af;
}
// guest 0x6ea461
{
Step s(m,0x6ea461,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea464
{
Step s(m,0x6ea464,5);
s.set_flag(512,less(s.reg(0,4),0xa23b20u,32));
s.set_flag(516,((s.reg(0,4)^0xa23b20u^(s.reg(0,4)-0xa23b20u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa23b20u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa23b20u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ea469
{
Step s(m,0x6ea469,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea49e;
}
// guest 0x6ea46b
{
Step s(m,0x6ea46b,5);
[[maybe_unused]] const Word t0=0xa23b20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea470
{
Step s(m,0x6ea470,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea471
{
Step s(m,0x6ea471,5);
return s.call(0x6ea420,0x6d5670,0x6ea476);
}
L6ea476:
// guest 0x6ea476
{
Step s(m,0x6ea476,3);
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
// guest 0x6ea479
{
Step s(m,0x6ea479,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea47b
{
Step s(m,0x6ea47b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea49e;
}
// guest 0x6ea47d
{
Step s(m,0x6ea47d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea480
{
Step s(m,0x6ea480,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea483
{
Step s(m,0x6ea483,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6ea489
{
Step s(m,0x6ea489,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea48a
{
Step s(m,0x6ea48a,5);
[[maybe_unused]] const Word t0=0x8d484cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea48f
{
Step s(m,0x6ea48f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea490
{
Step s(m,0x6ea490,5);
return s.call(0x6ea420,0x6e15d0,0x6ea495);
}
L6ea495:
// guest 0x6ea495
{
Step s(m,0x6ea495,3);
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
// guest 0x6ea498
{
Step s(m,0x6ea498,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea499
{
Step s(m,0x6ea499,3);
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
// guest 0x6ea49c
{
Step s(m,0x6ea49c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea49d
{
Step s(m,0x6ea49d,1);
return s.ret(0);
}
L6ea49e:
// guest 0x6ea49e
{
Step s(m,0x6ea49e,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea4a0
{
Step s(m,0x6ea4a0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea4a1
{
Step s(m,0x6ea4a1,5);
return s.call(0x6ea420,0x71fc50,0x6ea4a6);
}
L6ea4a6:
// guest 0x6ea4a6
{
Step s(m,0x6ea4a6,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6ea4a8
{
Step s(m,0x6ea4a8,3);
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
// guest 0x6ea4ab
{
Step s(m,0x6ea4ab,2);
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
// guest 0x6ea4ad
{
Step s(m,0x6ea4ad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea4f4;
}
L6ea4af:
// guest 0x6ea4af
{
Step s(m,0x6ea4af,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea4b3
{
Step s(m,0x6ea4b3,2);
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
// guest 0x6ea4b5
{
Step s(m,0x6ea4b5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ea4b8
{
Step s(m,0x6ea4b8,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x6ea4ba
{
Step s(m,0x6ea4ba,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea4c6;
}
// guest 0x6ea4bc
{
Step s(m,0x6ea4bc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea4bf
{
Step s(m,0x6ea4bf,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
L6ea4c1:
// guest 0x6ea4c1
{
Step s(m,0x6ea4c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea4c2
{
Step s(m,0x6ea4c2,2);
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
// guest 0x6ea4c4
{
Step s(m,0x6ea4c4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea4c5
{
Step s(m,0x6ea4c5,1);
return s.ret(0);
}
L6ea4c6:
// guest 0x6ea4c6
{
Step s(m,0x6ea4c6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ea4c9
{
Step s(m,0x6ea4c9,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6ea4d0:
// guest 0x6ea4d0
{
Step s(m,0x6ea4d0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6ea4d2
{
Step s(m,0x6ea4d2,3);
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
// guest 0x6ea4d5
{
Step s(m,0x6ea4d5,2);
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
// guest 0x6ea4d7
{
Step s(m,0x6ea4d7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea4d0;
}
// guest 0x6ea4d9
{
Step s(m,0x6ea4d9,2);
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
// guest 0x6ea4db
{
Step s(m,0x6ea4db,3);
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
// guest 0x6ea4de
{
Step s(m,0x6ea4de,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea4c1;
}
// guest 0x6ea4e0
{
Step s(m,0x6ea4e0,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6ea4e6
{
Step s(m,0x6ea4e6,5);
[[maybe_unused]] const Word t0=0x8d4828u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea4eb
{
Step s(m,0x6ea4eb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea4ec
{
Step s(m,0x6ea4ec,5);
return s.call(0x6ea420,0x6e0f80,0x6ea4f1);
}
L6ea4f1:
// guest 0x6ea4f1
{
Step s(m,0x6ea4f1,3);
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
L6ea4f4:
// guest 0x6ea4f4
{
Step s(m,0x6ea4f4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea4f5
{
Step s(m,0x6ea4f5,3);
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
// guest 0x6ea4f8
{
Step s(m,0x6ea4f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea4f9
{
Step s(m,0x6ea4f9,1);
return s.ret(0);
}
}
Transfer fn_6ea500(Machine& m,u32 pc){
switch(pc){
case 0x6ea500:goto L6ea500;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea500:
// guest 0x6ea500
{
Step s(m,0x6ea500,3);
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
// guest 0x6ea503
{
Step s(m,0x6ea503,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea507
{
Step s(m,0x6ea507,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea508
{
Step s(m,0x6ea508,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea509
{
Step s(m,0x6ea509,2);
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
// guest 0x6ea50b
{
Step s(m,0x6ea50b,2);
s.put(20,4,s.reg(8,4));
s.retire();
}
// guest 0x6ea50d
{
Step s(m,0x6ea50d,2);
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
// guest 0x6ea50f
{
Step s(m,0x6ea50f,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea513
{
Step s(m,0x6ea513,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea517
{
Step s(m,0x6ea517,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea524;
}
// guest 0x6ea519
{
Step s(m,0x6ea519,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea51a
{
Step s(m,0x6ea51a,3);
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
// guest 0x6ea51d
{
Step s(m,0x6ea51d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea51e
{
Step s(m,0x6ea51e,3);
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
// guest 0x6ea521
{
Step s(m,0x6ea521,3);
return s.ret(16);
}
L6ea524:
// guest 0x6ea524
{
Step s(m,0x6ea524,3);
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
// guest 0x6ea527
{
Step s(m,0x6ea527,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea528
{
Step s(m,0x6ea528,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6ea590;
}
// guest 0x6ea52a
{
Step s(m,0x6ea52a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea52c
{
Step s(m,0x6ea52c,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea584;
}
// guest 0x6ea52e
{
Step s(m,0x6ea52e,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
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
// guest 0x6ea532
{
Step s(m,0x6ea532,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea55e;
}
// guest 0x6ea534
{
Step s(m,0x6ea534,2);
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
// guest 0x6ea536
{
Step s(m,0x6ea536,2);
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
// guest 0x6ea538
{
Step s(m,0x6ea538,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea553;
}
// guest 0x6ea53a
{
Step s(m,0x6ea53a,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea53e
{
Step s(m,0x6ea53e,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(12,1,t0);
s.retire();
}
L6ea540:
// guest 0x6ea540
{
Step s(m,0x6ea540,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea544
{
Step s(m,0x6ea544,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,s.reg(12,1),8));
s.set_flag(516,((t3^s.reg(12,1)^(t3-s.reg(12,1)))>>4)&1);
s.set_flag(523,sborrow(t3,s.reg(12,1),8));
[[maybe_unused]] const Word t6=sub(t3,s.reg(12,1),8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x6ea547
{
Step s(m,0x6ea547,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea54c;
}
// guest 0x6ea549
{
Step s(m,0x6ea549,3);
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
L6ea54c:
// guest 0x6ea54c
{
Step s(m,0x6ea54c,3);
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
// guest 0x6ea54f
{
Step s(m,0x6ea54f,2);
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
// guest 0x6ea551
{
Step s(m,0x6ea551,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea540;
}
L6ea553:
// guest 0x6ea553
{
Step s(m,0x6ea553,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea554
{
Step s(m,0x6ea554,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6ea556
{
Step s(m,0x6ea556,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea557
{
Step s(m,0x6ea557,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea558
{
Step s(m,0x6ea558,3);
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
// guest 0x6ea55b
{
Step s(m,0x6ea55b,3);
return s.ret(16);
}
L6ea55e:
// guest 0x6ea55e
{
Step s(m,0x6ea55e,2);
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
// guest 0x6ea560
{
Step s(m,0x6ea560,2);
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
// guest 0x6ea562
{
Step s(m,0x6ea562,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea584;
}
// guest 0x6ea564
{
Step s(m,0x6ea564,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea568
{
Step s(m,0x6ea568,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6ea56a
{
Step s(m,0x6ea56a,6);
s.put(12,4,s.reg(12,4));
s.retire();
}
L6ea570:
// guest 0x6ea570
{
Step s(m,0x6ea570,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea574
{
Step s(m,0x6ea574,3);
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
// guest 0x6ea577
{
Step s(m,0x6ea577,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea6cd;
}
// guest 0x6ea57d
{
Step s(m,0x6ea57d,3);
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
// guest 0x6ea580
{
Step s(m,0x6ea580,2);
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
// guest 0x6ea582
{
Step s(m,0x6ea582,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea570;
}
L6ea584:
// guest 0x6ea584
{
Step s(m,0x6ea584,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea585
{
Step s(m,0x6ea585,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea586
{
Step s(m,0x6ea586,3);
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
// guest 0x6ea589
{
Step s(m,0x6ea589,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea58a
{
Step s(m,0x6ea58a,3);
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
// guest 0x6ea58d
{
Step s(m,0x6ea58d,3);
return s.ret(16);
}
L6ea590:
// guest 0x6ea590
{
Step s(m,0x6ea590,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea591
{
Step s(m,0x6ea591,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xffffffffu,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x6ea594
{
Step s(m,0x6ea594,2);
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
// guest 0x6ea596
{
Step s(m,0x6ea596,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xffffffffu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ea599
{
Step s(m,0x6ea599,2);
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
// guest 0x6ea59b
{
Step s(m,0x6ea59b,2);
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
// guest 0x6ea59d
{
Step s(m,0x6ea59d,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea5a1
{
Step s(m,0x6ea5a1,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea5a5
{
Step s(m,0x6ea5a5,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea5e6;
}
// guest 0x6ea5a7
{
Step s(m,0x6ea5a7,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ea5ab
{
Step s(m,0x6ea5ab,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x6ea5ae
{
Step s(m,0x6ea5ae,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
L6ea5b0:
// guest 0x6ea5b0
{
Step s(m,0x6ea5b0,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea5b4
{
Step s(m,0x6ea5b4,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,1,t2);
s.retire();
}
// guest 0x6ea5b7
{
Step s(m,0x6ea5b7,3);
s.put(4,4,zext(s.reg(8,1),8,32));
s.retire();
}
// guest 0x6ea5ba
{
Step s(m,0x6ea5ba,3);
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
// guest 0x6ea5bd
{
Step s(m,0x6ea5bd,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x6ea5c2
{
Step s(m,0x6ea5c2,2);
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
// guest 0x6ea5c4
{
Step s(m,0x6ea5c4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_or(t3,s.reg(20,4),32);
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
// guest 0x6ea5c8
{
Step s(m,0x6ea5c8,2);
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
// guest 0x6ea5ca
{
Step s(m,0x6ea5ca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea5d0;
}
// guest 0x6ea5cc
{
Step s(m,0x6ea5cc,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6ea5d0:
// guest 0x6ea5d0
{
Step s(m,0x6ea5d0,3);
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
// guest 0x6ea5d3
{
Step s(m,0x6ea5d3,3);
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
// guest 0x6ea5d6
{
Step s(m,0x6ea5d6,2);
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
// guest 0x6ea5d8
{
Step s(m,0x6ea5d8,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea5b0;
}
// guest 0x6ea5da
{
Step s(m,0x6ea5da,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea5de
{
Step s(m,0x6ea5de,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea5e2
{
Step s(m,0x6ea5e2,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
L6ea5e6:
// guest 0x6ea5e6
{
Step s(m,0x6ea5e6,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea5ea
{
Step s(m,0x6ea5ea,4);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(4,4,zext(t2,8,32));
s.retire();
}
// guest 0x6ea5ee
{
Step s(m,0x6ea5ee,3);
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
// guest 0x6ea5f1
{
Step s(m,0x6ea5f1,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x6ea5f6
{
Step s(m,0x6ea5f6,2);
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
// guest 0x6ea5f8
{
Step s(m,0x6ea5f8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_or(s.reg(12,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea5fa
{
Step s(m,0x6ea5fa,2);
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
// guest 0x6ea5fc
{
Step s(m,0x6ea5fc,2);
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
// guest 0x6ea5fe
{
Step s(m,0x6ea5fe,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea602
{
Step s(m,0x6ea602,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea6a8;
}
// guest 0x6ea608
{
Step s(m,0x6ea608,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea60c
{
Step s(m,0x6ea60c,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea60f
{
Step s(m,0x6ea60f,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(4,1,t3);
s.retire();
}
// guest 0x6ea613
{
Step s(m,0x6ea613,4);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x6ea617
{
Step s(m,0x6ea617,2);
s.retire();
goto L6ea620;
}
L6ea620:
// guest 0x6ea620
{
Step s(m,0x6ea620,4);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x6ea624
{
Step s(m,0x6ea624,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(t4,s.reg(4,1),8));
s.set_flag(516,((t4^s.reg(4,1)^(t4-s.reg(4,1)))>>4)&1);
s.set_flag(523,sborrow(t4,s.reg(4,1),8));
[[maybe_unused]] const Word t7=sub(t4,s.reg(4,1),8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x6ea628
{
Step s(m,0x6ea628,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea687;
}
// guest 0x6ea62a
{
Step s(m,0x6ea62a,2);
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
// guest 0x6ea62c
{
Step s(m,0x6ea62c,2);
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
// guest 0x6ea62e
{
Step s(m,0x6ea62e,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea65b;
}
// guest 0x6ea630
{
Step s(m,0x6ea630,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea634
{
Step s(m,0x6ea634,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea637
{
Step s(m,0x6ea637,2);
s.retire();
goto L6ea640;
}
L6ea640:
// guest 0x6ea640
{
Step s(m,0x6ea640,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(0,1,t2);
s.retire();
}
// guest 0x6ea643
{
Step s(m,0x6ea643,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea647
{
Step s(m,0x6ea647,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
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
// guest 0x6ea64a
{
Step s(m,0x6ea64a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea653;
}
// guest 0x6ea64c
{
Step s(m,0x6ea64c,3);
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
// guest 0x6ea64f
{
Step s(m,0x6ea64f,2);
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
// guest 0x6ea651
{
Step s(m,0x6ea651,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea640;
}
L6ea653:
// guest 0x6ea653
{
Step s(m,0x6ea653,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea657
{
Step s(m,0x6ea657,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
L6ea65b:
// guest 0x6ea65b
{
Step s(m,0x6ea65b,2);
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
// guest 0x6ea65d
{
Step s(m,0x6ea65d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea66f;
}
// guest 0x6ea65f
{
Step s(m,0x6ea65f,5);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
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
// guest 0x6ea664
{
Step s(m,0x6ea664,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea6bc;
}
// guest 0x6ea666
{
Step s(m,0x6ea666,5);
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
// guest 0x6ea66b
{
Step s(m,0x6ea66b,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(28,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ea66d
{
Step s(m,0x6ea66d,2);
s.retire();
goto L6ea69b;
}
L6ea66f:
// guest 0x6ea66f
{
Step s(m,0x6ea66f,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(4,4,zext(t2,8,32));
s.retire();
}
// guest 0x6ea673
{
Step s(m,0x6ea673,3);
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
// guest 0x6ea676
{
Step s(m,0x6ea676,5);
s.put(24,4,0x1u);
s.retire();
}
// guest 0x6ea67b
{
Step s(m,0x6ea67b,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.put(24,4,shl(s.reg(24,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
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
// guest 0x6ea67d
{
Step s(m,0x6ea67d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea67f
{
Step s(m,0x6ea67f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea699;
}
// guest 0x6ea681
{
Step s(m,0x6ea681,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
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
// guest 0x6ea685
{
Step s(m,0x6ea685,2);
s.retire();
goto L6ea69b;
}
L6ea687:
// guest 0x6ea687
{
Step s(m,0x6ea687,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(4,4,zext(t2,8,32));
s.retire();
}
// guest 0x6ea68b
{
Step s(m,0x6ea68b,3);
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
// guest 0x6ea68e
{
Step s(m,0x6ea68e,5);
s.put(24,4,0x1u);
s.retire();
}
// guest 0x6ea693
{
Step s(m,0x6ea693,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.put(24,4,shl(s.reg(24,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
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
// guest 0x6ea695
{
Step s(m,0x6ea695,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ea697
{
Step s(m,0x6ea697,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea69b;
}
L6ea699:
// guest 0x6ea699
{
Step s(m,0x6ea699,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(0,4)^(s.reg(8,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(0,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L6ea69b:
// guest 0x6ea69b
{
Step s(m,0x6ea69b,3);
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
// guest 0x6ea69e
{
Step s(m,0x6ea69e,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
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
// guest 0x6ea6a2
{
Step s(m,0x6ea6a2,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ea620;
}
L6ea6a8:
// guest 0x6ea6a8
{
Step s(m,0x6ea6a8,5);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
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
// guest 0x6ea6ad
{
Step s(m,0x6ea6ad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea6c8;
}
// guest 0x6ea6af
{
Step s(m,0x6ea6af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea6b0
{
Step s(m,0x6ea6b0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea6b1
{
Step s(m,0x6ea6b1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea6b2
{
Step s(m,0x6ea6b2,3);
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
// guest 0x6ea6b5
{
Step s(m,0x6ea6b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea6b6
{
Step s(m,0x6ea6b6,3);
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
// guest 0x6ea6b9
{
Step s(m,0x6ea6b9,3);
return s.ret(16);
}
L6ea6bc:
// guest 0x6ea6bc
{
Step s(m,0x6ea6bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea6bd
{
Step s(m,0x6ea6bd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea6be
{
Step s(m,0x6ea6be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea6bf
{
Step s(m,0x6ea6bf,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x6ea6c1
{
Step s(m,0x6ea6c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea6c2
{
Step s(m,0x6ea6c2,3);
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
// guest 0x6ea6c5
{
Step s(m,0x6ea6c5,3);
return s.ret(16);
}
L6ea6c8:
// guest 0x6ea6c8
{
Step s(m,0x6ea6c8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea6cc
{
Step s(m,0x6ea6cc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L6ea6cd:
// guest 0x6ea6cd
{
Step s(m,0x6ea6cd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ea6ce
{
Step s(m,0x6ea6ce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea6cf
{
Step s(m,0x6ea6cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea6d0
{
Step s(m,0x6ea6d0,3);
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
// guest 0x6ea6d3
{
Step s(m,0x6ea6d3,3);
return s.ret(16);
}
}
Transfer fn_6ea6e0(Machine& m,u32 pc){
switch(pc){
case 0x6ea6e0:goto L6ea6e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ea6e0:
// guest 0x6ea6e0
{
Step s(m,0x6ea6e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea6e1
{
Step s(m,0x6ea6e1,2);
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
// guest 0x6ea6e3
{
Step s(m,0x6ea6e3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea6fa;
}
// guest 0x6ea6e5
{
Step s(m,0x6ea6e5,2);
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
// guest 0x6ea6e7
{
Step s(m,0x6ea6e7,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea6f0;
}
// guest 0x6ea6e9
{
Step s(m,0x6ea6e9,3);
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
// guest 0x6ea6ec
{
Step s(m,0x6ea6ec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea6ed
{
Step s(m,0x6ea6ed,3);
return s.ret(12);
}
L6ea6f0:
// guest 0x6ea6f0
{
Step s(m,0x6ea6f0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea6f4
{
Step s(m,0x6ea6f4,2);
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
// guest 0x6ea6f6
{
Step s(m,0x6ea6f6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea6f7
{
Step s(m,0x6ea6f7,3);
return s.ret(12);
}
L6ea6fa:
// guest 0x6ea6fa
{
Step s(m,0x6ea6fa,3);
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
// guest 0x6ea6fd
{
Step s(m,0x6ea6fd,2);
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
// guest 0x6ea6ff
{
Step s(m,0x6ea6ff,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea700
{
Step s(m,0x6ea700,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ea704
{
Step s(m,0x6ea704,2);
s.put(20,4,s.reg(4,4));
s.retire();
}
// guest 0x6ea706
{
Step s(m,0x6ea706,6);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L6ea7ba;
}
// guest 0x6ea70c
{
Step s(m,0x6ea70c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea70d
{
Step s(m,0x6ea70d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ea70e
{
Step s(m,0x6ea70e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L6ea710:
// guest 0x6ea710
{
Step s(m,0x6ea710,3);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x6ea713
{
Step s(m,0x6ea713,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea717
{
Step s(m,0x6ea717,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ea71b
{
Step s(m,0x6ea71b,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x6ea71d
{
Step s(m,0x6ea71d,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea720
{
Step s(m,0x6ea720,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6ea736;
}
L6ea722:
// guest 0x6ea722
{
Step s(m,0x6ea722,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ea724
{
Step s(m,0x6ea724,2);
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
// guest 0x6ea726
{
Step s(m,0x6ea726,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea73a;
}
// guest 0x6ea728
{
Step s(m,0x6ea728,3);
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
// guest 0x6ea72b
{
Step s(m,0x6ea72b,3);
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
// guest 0x6ea72e
{
Step s(m,0x6ea72e,3);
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
// guest 0x6ea731
{
Step s(m,0x6ea731,3);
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
// guest 0x6ea734
{
Step s(m,0x6ea734,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea722;
}
L6ea736:
// guest 0x6ea736
{
Step s(m,0x6ea736,2);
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
// guest 0x6ea738
{
Step s(m,0x6ea738,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea797;
}
L6ea73a:
// guest 0x6ea73a
{
Step s(m,0x6ea73a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(0,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea73d
{
Step s(m,0x6ea73d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea740
{
Step s(m,0x6ea740,2);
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
// guest 0x6ea742
{
Step s(m,0x6ea742,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea789;
}
// guest 0x6ea744
{
Step s(m,0x6ea744,3);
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
// guest 0x6ea747
{
Step s(m,0x6ea747,3);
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
// guest 0x6ea74a
{
Step s(m,0x6ea74a,3);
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
// guest 0x6ea74d
{
Step s(m,0x6ea74d,2);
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
// guest 0x6ea74f
{
Step s(m,0x6ea74f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea797;
}
// guest 0x6ea751
{
Step s(m,0x6ea751,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(0,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea754
{
Step s(m,0x6ea754,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea757
{
Step s(m,0x6ea757,2);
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
// guest 0x6ea759
{
Step s(m,0x6ea759,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea789;
}
// guest 0x6ea75b
{
Step s(m,0x6ea75b,3);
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
// guest 0x6ea75e
{
Step s(m,0x6ea75e,3);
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
// guest 0x6ea761
{
Step s(m,0x6ea761,3);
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
// guest 0x6ea764
{
Step s(m,0x6ea764,2);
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
// guest 0x6ea766
{
Step s(m,0x6ea766,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea797;
}
// guest 0x6ea768
{
Step s(m,0x6ea768,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(0,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea76b
{
Step s(m,0x6ea76b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea76e
{
Step s(m,0x6ea76e,2);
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
// guest 0x6ea770
{
Step s(m,0x6ea770,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea789;
}
// guest 0x6ea772
{
Step s(m,0x6ea772,3);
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
// guest 0x6ea775
{
Step s(m,0x6ea775,3);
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
// guest 0x6ea778
{
Step s(m,0x6ea778,3);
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
// guest 0x6ea77b
{
Step s(m,0x6ea77b,2);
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
// guest 0x6ea77d
{
Step s(m,0x6ea77d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea797;
}
// guest 0x6ea77f
{
Step s(m,0x6ea77f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea782
{
Step s(m,0x6ea782,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ea785
{
Step s(m,0x6ea785,2);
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
// guest 0x6ea787
{
Step s(m,0x6ea787,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea797;
}
L6ea789:
// guest 0x6ea789
{
Step s(m,0x6ea789,2);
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
// guest 0x6ea78b
{
Step s(m,0x6ea78b,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x6ea790
{
Step s(m,0x6ea790,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6ea799;
}
// guest 0x6ea792
{
Step s(m,0x6ea792,3);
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
// guest 0x6ea795
{
Step s(m,0x6ea795,2);
s.retire();
goto L6ea799;
}
L6ea797:
// guest 0x6ea797
{
Step s(m,0x6ea797,2);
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
L6ea799:
// guest 0x6ea799
{
Step s(m,0x6ea799,2);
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
// guest 0x6ea79b
{
Step s(m,0x6ea79b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ea7b1;
}
// guest 0x6ea79d
{
Step s(m,0x6ea79d,3);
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
// guest 0x6ea7a0
{
Step s(m,0x6ea7a0,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ea710;
}
// guest 0x6ea7a6
{
Step s(m,0x6ea7a6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea7aa
{
Step s(m,0x6ea7aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea7ab
{
Step s(m,0x6ea7ab,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ea7ac
{
Step s(m,0x6ea7ac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea7ad
{
Step s(m,0x6ea7ad,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea7ae
{
Step s(m,0x6ea7ae,3);
return s.ret(12);
}
L6ea7b1:
// guest 0x6ea7b1
{
Step s(m,0x6ea7b1,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ea7b5
{
Step s(m,0x6ea7b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ea7b6
{
Step s(m,0x6ea7b6,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ea7b9
{
Step s(m,0x6ea7b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L6ea7ba:
// guest 0x6ea7ba
{
Step s(m,0x6ea7ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ea7bb
{
Step s(m,0x6ea7bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ea7bc
{
Step s(m,0x6ea7bc,3);
return s.ret(12);
}
}
Transfer fn_6eb020(Machine& m,u32 pc){
switch(pc){
case 0x6eb020:goto L6eb020;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eb020:
// guest 0x6eb020
{
Step s(m,0x6eb020,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb024
{
Step s(m,0x6eb024,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb028
{
Step s(m,0x6eb028,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb029
{
Step s(m,0x6eb029,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb02c
{
Step s(m,0x6eb02c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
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
// guest 0x6eb02f
{
Step s(m,0x6eb02f,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0d3;
}
// guest 0x6eb035
{
Step s(m,0x6eb035,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb038
{
Step s(m,0x6eb038,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x6eb03a
{
Step s(m,0x6eb03a,3);
s.set_flag(512,carry(s.reg(4,4),0x14u,32));
s.set_flag(516,((s.reg(4,4)^0x14u^(s.reg(4,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x14u,32));
s.put(4,4,add(s.reg(4,4),0x14u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb03d
{
Step s(m,0x6eb03d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(0,1),t1,8));
s.set_flag(516,((s.reg(0,1)^t1^(s.reg(0,1)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,1),t1,8));
[[maybe_unused]] const Word t4=sub(s.reg(0,1),t1,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6eb03f
{
Step s(m,0x6eb03f,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0d3;
}
// guest 0x6eb045
{
Step s(m,0x6eb045,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6eb047
{
Step s(m,0x6eb047,3);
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
// guest 0x6eb04a
{
Step s(m,0x6eb04a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb04b
{
Step s(m,0x6eb04b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6eb064;
}
// guest 0x6eb04d
{
Step s(m,0x6eb04d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L6eb050:
// guest 0x6eb050
{
Step s(m,0x6eb050,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x6eb052
{
Step s(m,0x6eb052,2);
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
// guest 0x6eb054
{
Step s(m,0x6eb054,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb068;
}
// guest 0x6eb056
{
Step s(m,0x6eb056,3);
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
// guest 0x6eb059
{
Step s(m,0x6eb059,3);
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
// guest 0x6eb05c
{
Step s(m,0x6eb05c,3);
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
// guest 0x6eb05f
{
Step s(m,0x6eb05f,3);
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
// guest 0x6eb062
{
Step s(m,0x6eb062,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb050;
}
L6eb064:
// guest 0x6eb064
{
Step s(m,0x6eb064,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb066
{
Step s(m,0x6eb066,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb0c5;
}
L6eb068:
// guest 0x6eb068
{
Step s(m,0x6eb068,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb06b
{
Step s(m,0x6eb06b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb06e
{
Step s(m,0x6eb06e,2);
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
// guest 0x6eb070
{
Step s(m,0x6eb070,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0b7;
}
// guest 0x6eb072
{
Step s(m,0x6eb072,3);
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
// guest 0x6eb075
{
Step s(m,0x6eb075,3);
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
// guest 0x6eb078
{
Step s(m,0x6eb078,3);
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
// guest 0x6eb07b
{
Step s(m,0x6eb07b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb07d
{
Step s(m,0x6eb07d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb0c5;
}
// guest 0x6eb07f
{
Step s(m,0x6eb07f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb082
{
Step s(m,0x6eb082,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb085
{
Step s(m,0x6eb085,2);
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
// guest 0x6eb087
{
Step s(m,0x6eb087,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0b7;
}
// guest 0x6eb089
{
Step s(m,0x6eb089,3);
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
// guest 0x6eb08c
{
Step s(m,0x6eb08c,3);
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
// guest 0x6eb08f
{
Step s(m,0x6eb08f,3);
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
// guest 0x6eb092
{
Step s(m,0x6eb092,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb094
{
Step s(m,0x6eb094,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb0c5;
}
// guest 0x6eb096
{
Step s(m,0x6eb096,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb099
{
Step s(m,0x6eb099,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb09c
{
Step s(m,0x6eb09c,2);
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
// guest 0x6eb09e
{
Step s(m,0x6eb09e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0b7;
}
// guest 0x6eb0a0
{
Step s(m,0x6eb0a0,3);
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
// guest 0x6eb0a3
{
Step s(m,0x6eb0a3,3);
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
// guest 0x6eb0a6
{
Step s(m,0x6eb0a6,3);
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
// guest 0x6eb0a9
{
Step s(m,0x6eb0a9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb0ab
{
Step s(m,0x6eb0ab,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb0c5;
}
// guest 0x6eb0ad
{
Step s(m,0x6eb0ad,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb0b0
{
Step s(m,0x6eb0b0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(4,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb0b3
{
Step s(m,0x6eb0b3,2);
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
// guest 0x6eb0b5
{
Step s(m,0x6eb0b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb0c5;
}
L6eb0b7:
// guest 0x6eb0b7
{
Step s(m,0x6eb0b7,2);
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
// guest 0x6eb0b9
{
Step s(m,0x6eb0b9,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6eb0be
{
Step s(m,0x6eb0be,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb0c7;
}
// guest 0x6eb0c0
{
Step s(m,0x6eb0c0,3);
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
// guest 0x6eb0c3
{
Step s(m,0x6eb0c3,2);
s.retire();
goto L6eb0c7;
}
L6eb0c5:
// guest 0x6eb0c5
{
Step s(m,0x6eb0c5,2);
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
L6eb0c7:
// guest 0x6eb0c7
{
Step s(m,0x6eb0c7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb0c9
{
Step s(m,0x6eb0c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb0ca
{
Step s(m,0x6eb0ca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb0d3;
}
// guest 0x6eb0cc
{
Step s(m,0x6eb0cc,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6eb0d1
{
Step s(m,0x6eb0d1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb0d2
{
Step s(m,0x6eb0d2,1);
return s.ret(0);
}
L6eb0d3:
// guest 0x6eb0d3
{
Step s(m,0x6eb0d3,2);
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
// guest 0x6eb0d5
{
Step s(m,0x6eb0d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb0d6
{
Step s(m,0x6eb0d6,1);
return s.ret(0);
}
}
Transfer fn_6eb0e0(Machine& m,u32 pc){
switch(pc){
case 0x6eb0e0:goto L6eb0e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eb0e0:
// guest 0x6eb0e0
{
Step s(m,0x6eb0e0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb0e1
{
Step s(m,0x6eb0e1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb0e5
{
Step s(m,0x6eb0e5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb0e8
{
Step s(m,0x6eb0e8,3);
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
// guest 0x6eb0eb
{
Step s(m,0x6eb0eb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb127;
}
// guest 0x6eb0ed
{
Step s(m,0x6eb0ed,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,4,zext(t1,8,32));
s.retire();
}
// guest 0x6eb0f1
{
Step s(m,0x6eb0f1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb0f4
{
Step s(m,0x6eb0f4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb0f5
{
Step s(m,0x6eb0f5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb0f8
{
Step s(m,0x6eb0f8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xffffffffu,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb0fb
{
Step s(m,0x6eb0fb,3);
[[maybe_unused]] const Word t0=bit_and(0x7u,0x1fu,32);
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
// guest 0x6eb0fe
{
Step s(m,0x6eb0fe,2);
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
// guest 0x6eb100
{
Step s(m,0x6eb100,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb117;
}
// guest 0x6eb102
{
Step s(m,0x6eb102,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6eb103:
// guest 0x6eb103
{
Step s(m,0x6eb103,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb106
{
Step s(m,0x6eb106,6);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(0xf4243u,32,64);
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
// guest 0x6eb10c
{
Step s(m,0x6eb10c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb10e
{
Step s(m,0x6eb10e,3);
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
// guest 0x6eb111
{
Step s(m,0x6eb111,3);
s.set_flag(512,less(s.reg(8,4),0x1u,32));
s.set_flag(516,((s.reg(8,4)^0x1u^(s.reg(8,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x1u,32));
s.put(8,4,sub(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb114
{
Step s(m,0x6eb114,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb103;
}
// guest 0x6eb116
{
Step s(m,0x6eb116,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L6eb117:
// guest 0x6eb117
{
Step s(m,0x6eb117,2);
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
// guest 0x6eb119
{
Step s(m,0x6eb119,3);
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
// guest 0x6eb11c
{
Step s(m,0x6eb11c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb11d
{
Step s(m,0x6eb11d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb124;
}
// guest 0x6eb11f
{
Step s(m,0x6eb11f,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
L6eb124:
// guest 0x6eb124
{
Step s(m,0x6eb124,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6eb127:
// guest 0x6eb127
{
Step s(m,0x6eb127,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb128
{
Step s(m,0x6eb128,1);
return s.ret(0);
}
}
Transfer fn_6eb3e0(Machine& m,u32 pc){
switch(pc){
case 0x6eb3e0:goto L6eb3e0;
case 0x6eb420:goto L6eb420;
case 0x6eb44c:goto L6eb44c;
case 0x6eb46e:goto L6eb46e;
case 0x6eb489:goto L6eb489;
case 0x6eb4ad:goto L6eb4ad;
case 0x6eb521:goto L6eb521;
case 0x6eb53e:goto L6eb53e;
case 0x6eb54a:goto L6eb54a;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eb3e0:
// guest 0x6eb3e0
{
Step s(m,0x6eb3e0,3);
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
// guest 0x6eb3e3
{
Step s(m,0x6eb3e3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb3e4
{
Step s(m,0x6eb3e4,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb3e8
{
Step s(m,0x6eb3e8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6eb3ec
{
Step s(m,0x6eb3ec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb3ed
{
Step s(m,0x6eb3ed,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb3f1
{
Step s(m,0x6eb3f1,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb3f6
{
Step s(m,0x6eb3f6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb3fa
{
Step s(m,0x6eb3fa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb3fb
{
Step s(m,0x6eb3fb,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb400
{
Step s(m,0x6eb400,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb404
{
Step s(m,0x6eb404,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb405
{
Step s(m,0x6eb405,5);
[[maybe_unused]] const Word t0=0x8d49d0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb40a
{
Step s(m,0x6eb40a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb40b
{
Step s(m,0x6eb40b,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb413
{
Step s(m,0x6eb413,8);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb41b
{
Step s(m,0x6eb41b,5);
return s.call(0x6eb3e0,0x6e7cb0,0x6eb420);
}
L6eb420:
// guest 0x6eb420
{
Step s(m,0x6eb420,3);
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
// guest 0x6eb423
{
Step s(m,0x6eb423,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb425
{
Step s(m,0x6eb425,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb42c;
}
// guest 0x6eb427
{
Step s(m,0x6eb427,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb428
{
Step s(m,0x6eb428,3);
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
// guest 0x6eb42b
{
Step s(m,0x6eb42b,1);
return s.ret(0);
}
L6eb42c:
// guest 0x6eb42c
{
Step s(m,0x6eb42c,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb430
{
Step s(m,0x6eb430,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1b450u,32));
s.set_flag(516,((t2^0xa1b450u^(t2-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1b450u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1b450u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6eb437
{
Step s(m,0x6eb437,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb438
{
Step s(m,0x6eb438,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb4c1;
}
// guest 0x6eb43e
{
Step s(m,0x6eb43e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb441
{
Step s(m,0x6eb441,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb446
{
Step s(m,0x6eb446,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb447
{
Step s(m,0x6eb447,5);
return s.call(0x6eb3e0,0x6d5670,0x6eb44c);
}
L6eb44c:
// guest 0x6eb44c
{
Step s(m,0x6eb44c,3);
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
// guest 0x6eb44f
{
Step s(m,0x6eb44f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb451
{
Step s(m,0x6eb451,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb455
{
Step s(m,0x6eb455,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb4c1;
}
// guest 0x6eb457
{
Step s(m,0x6eb457,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa23b20u,32));
s.set_flag(516,((t2^0xa23b20u^(t2-0xa23b20u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa23b20u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa23b20u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6eb45e
{
Step s(m,0x6eb45e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb49c;
}
// guest 0x6eb460
{
Step s(m,0x6eb460,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb463
{
Step s(m,0x6eb463,5);
[[maybe_unused]] const Word t0=0xa23b20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb468
{
Step s(m,0x6eb468,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb469
{
Step s(m,0x6eb469,5);
return s.call(0x6eb3e0,0x6d5670,0x6eb46e);
}
L6eb46e:
// guest 0x6eb46e
{
Step s(m,0x6eb46e,3);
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
// guest 0x6eb471
{
Step s(m,0x6eb471,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb473
{
Step s(m,0x6eb473,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb498;
}
// guest 0x6eb475
{
Step s(m,0x6eb475,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb479
{
Step s(m,0x6eb479,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6eb47d
{
Step s(m,0x6eb47d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb47e
{
Step s(m,0x6eb47e,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb482
{
Step s(m,0x6eb482,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb483
{
Step s(m,0x6eb483,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb484
{
Step s(m,0x6eb484,5);
return s.call(0x6eb3e0,0x701880,0x6eb489);
}
L6eb489:
// guest 0x6eb489
{
Step s(m,0x6eb489,3);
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
// guest 0x6eb48c
{
Step s(m,0x6eb48c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb48e
{
Step s(m,0x6eb48e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb4d1;
}
// guest 0x6eb490
{
Step s(m,0x6eb490,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb491
{
Step s(m,0x6eb491,2);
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
// guest 0x6eb493
{
Step s(m,0x6eb493,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb494
{
Step s(m,0x6eb494,3);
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
// guest 0x6eb497
{
Step s(m,0x6eb497,1);
return s.ret(0);
}
L6eb498:
// guest 0x6eb498
{
Step s(m,0x6eb498,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L6eb49c:
// guest 0x6eb49c
{
Step s(m,0x6eb49c,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb4a0
{
Step s(m,0x6eb4a0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb4a4
{
Step s(m,0x6eb4a4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb4a5
{
Step s(m,0x6eb4a5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb4a6
{
Step s(m,0x6eb4a6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb4a7
{
Step s(m,0x6eb4a7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb4a8
{
Step s(m,0x6eb4a8,5);
return s.call(0x6eb3e0,0x7204c0,0x6eb4ad);
}
L6eb4ad:
// guest 0x6eb4ad
{
Step s(m,0x6eb4ad,3);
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
// guest 0x6eb4b0
{
Step s(m,0x6eb4b0,3);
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
// guest 0x6eb4b3
{
Step s(m,0x6eb4b3,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb544;
}
// guest 0x6eb4b9
{
Step s(m,0x6eb4b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb4ba
{
Step s(m,0x6eb4ba,2);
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
// guest 0x6eb4bc
{
Step s(m,0x6eb4bc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb4bd
{
Step s(m,0x6eb4bd,3);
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
// guest 0x6eb4c0
{
Step s(m,0x6eb4c0,1);
return s.ret(0);
}
L6eb4c1:
// guest 0x6eb4c1
{
Step s(m,0x6eb4c1,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb4c4
{
Step s(m,0x6eb4c4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb4c8
{
Step s(m,0x6eb4c8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb4cb
{
Step s(m,0x6eb4cb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb4cf
{
Step s(m,0x6eb4cf,2);
s.retire();
goto L6eb4d5;
}
L6eb4d1:
// guest 0x6eb4d1
{
Step s(m,0x6eb4d1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L6eb4d5:
// guest 0x6eb4d5
{
Step s(m,0x6eb4d5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb4d8
{
Step s(m,0x6eb4d8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb4dc
{
Step s(m,0x6eb4dc,2);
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
// guest 0x6eb4de
{
Step s(m,0x6eb4de,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb4e4;
}
// guest 0x6eb4e0
{
Step s(m,0x6eb4e0,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x6eb4e2
{
Step s(m,0x6eb4e2,2);
s.retire();
goto L6eb4ea;
}
L6eb4e4:
// guest 0x6eb4e4
{
Step s(m,0x6eb4e4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb4e6
{
Step s(m,0x6eb4e6,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb4f8;
}
// guest 0x6eb4e8
{
Step s(m,0x6eb4e8,2);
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
L6eb4ea:
// guest 0x6eb4ea
{
Step s(m,0x6eb4ea,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb4ec
{
Step s(m,0x6eb4ec,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb4f0
{
Step s(m,0x6eb4f0,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb4f8;
}
// guest 0x6eb4f2
{
Step s(m,0x6eb4f2,2);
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
// guest 0x6eb4f4
{
Step s(m,0x6eb4f4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6eb4f8:
// guest 0x6eb4f8
{
Step s(m,0x6eb4f8,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb4fc
{
Step s(m,0x6eb4fc,2);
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
// guest 0x6eb4fe
{
Step s(m,0x6eb4fe,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb50e;
}
// guest 0x6eb500
{
Step s(m,0x6eb500,2);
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
// guest 0x6eb502
{
Step s(m,0x6eb502,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb506
{
Step s(m,0x6eb506,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb50e;
}
// guest 0x6eb508
{
Step s(m,0x6eb508,2);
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
// guest 0x6eb50a
{
Step s(m,0x6eb50a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6eb50e:
// guest 0x6eb50e
{
Step s(m,0x6eb50e,2);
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
// guest 0x6eb510
{
Step s(m,0x6eb510,2);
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
// guest 0x6eb512
{
Step s(m,0x6eb512,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb52a;
}
// guest 0x6eb514
{
Step s(m,0x6eb514,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb516
{
Step s(m,0x6eb516,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb542;
}
// guest 0x6eb518
{
Step s(m,0x6eb518,3);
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
// guest 0x6eb51b
{
Step s(m,0x6eb51b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb51c
{
Step s(m,0x6eb51c,5);
return s.call(0x6eb3e0,0x705120,0x6eb521);
}
L6eb521:
// guest 0x6eb521
{
Step s(m,0x6eb521,3);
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
// guest 0x6eb524
{
Step s(m,0x6eb524,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb525
{
Step s(m,0x6eb525,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb526
{
Step s(m,0x6eb526,3);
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
// guest 0x6eb529
{
Step s(m,0x6eb529,1);
return s.ret(0);
}
L6eb52a:
// guest 0x6eb52a
{
Step s(m,0x6eb52a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb52e
{
Step s(m,0x6eb52e,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb530
{
Step s(m,0x6eb530,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb531
{
Step s(m,0x6eb531,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb532
{
Step s(m,0x6eb532,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x6eb536
{
Step s(m,0x6eb536,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb537
{
Step s(m,0x6eb537,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x6eb539
{
Step s(m,0x6eb539,5);
return s.call(0x6eb3e0,0x6ea500,0x6eb53e);
}
L6eb53e:
// guest 0x6eb53e
{
Step s(m,0x6eb53e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb540
{
Step s(m,0x6eb540,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb544;
}
L6eb542:
// guest 0x6eb542
{
Step s(m,0x6eb542,2);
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
L6eb544:
// guest 0x6eb544
{
Step s(m,0x6eb544,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb545
{
Step s(m,0x6eb545,5);
return s.call(0x6eb3e0,0x705120,0x6eb54a);
}
L6eb54a:
// guest 0x6eb54a
{
Step s(m,0x6eb54a,3);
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
// guest 0x6eb54d
{
Step s(m,0x6eb54d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb54e
{
Step s(m,0x6eb54e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb54f
{
Step s(m,0x6eb54f,3);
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
// guest 0x6eb552
{
Step s(m,0x6eb552,1);
return s.ret(0);
}
}
Transfer fn_6eb5b0(Machine& m,u32 pc){
switch(pc){
case 0x6eb5b0:goto L6eb5b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eb5b0:
// guest 0x6eb5b0
{
Step s(m,0x6eb5b0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb5b1
{
Step s(m,0x6eb5b1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb5b5
{
Step s(m,0x6eb5b5,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb5b6
{
Step s(m,0x6eb5b6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb5ba
{
Step s(m,0x6eb5ba,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb5bb
{
Step s(m,0x6eb5bb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb5bf
{
Step s(m,0x6eb5bf,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb5c0
{
Step s(m,0x6eb5c0,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb5c4
{
Step s(m,0x6eb5c4,2);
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
// guest 0x6eb5c6
{
Step s(m,0x6eb5c6,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb5d6;
}
// guest 0x6eb5c8
{
Step s(m,0x6eb5c8,2);
s.set_flag(512,carry(s.reg(28,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(4,4)^(s.reg(28,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),s.reg(4,4),32));
s.put(28,4,add(s.reg(28,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb5ca
{
Step s(m,0x6eb5ca,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb5ce
{
Step s(m,0x6eb5ce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb5d6;
}
// guest 0x6eb5d0
{
Step s(m,0x6eb5d0,2);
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
// guest 0x6eb5d2
{
Step s(m,0x6eb5d2,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
L6eb5d6:
// guest 0x6eb5d6
{
Step s(m,0x6eb5d6,2);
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
// guest 0x6eb5d8
{
Step s(m,0x6eb5d8,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb5de;
}
// guest 0x6eb5da
{
Step s(m,0x6eb5da,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x6eb5dc
{
Step s(m,0x6eb5dc,2);
s.retire();
goto L6eb5e8;
}
L6eb5de:
// guest 0x6eb5de
{
Step s(m,0x6eb5de,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb5e0
{
Step s(m,0x6eb5e0,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb5e8;
}
// guest 0x6eb5e2
{
Step s(m,0x6eb5e2,2);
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
// guest 0x6eb5e4
{
Step s(m,0x6eb5e4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb5e8;
}
// guest 0x6eb5e6
{
Step s(m,0x6eb5e6,2);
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
L6eb5e8:
// guest 0x6eb5e8
{
Step s(m,0x6eb5e8,2);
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
// guest 0x6eb5ea
{
Step s(m,0x6eb5ea,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb5fd;
}
// guest 0x6eb5ec
{
Step s(m,0x6eb5ec,2);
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
// guest 0x6eb5ee
{
Step s(m,0x6eb5ee,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb7d1;
}
L6eb5f4:
// guest 0x6eb5f4
{
Step s(m,0x6eb5f4,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6eb5f6
{
Step s(m,0x6eb5f6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb5f7
{
Step s(m,0x6eb5f7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb5f8
{
Step s(m,0x6eb5f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb5f9
{
Step s(m,0x6eb5f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb5fa
{
Step s(m,0x6eb5fa,3);
return s.ret(16);
}
L6eb5fd:
// guest 0x6eb5fd
{
Step s(m,0x6eb5fd,2);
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
// guest 0x6eb5ff
{
Step s(m,0x6eb5ff,2);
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
// guest 0x6eb601
{
Step s(m,0x6eb601,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6f4;
}
// guest 0x6eb607
{
Step s(m,0x6eb607,2);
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
// guest 0x6eb609
{
Step s(m,0x6eb609,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb7ce;
}
// guest 0x6eb60f
{
Step s(m,0x6eb60f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6eb611
{
Step s(m,0x6eb611,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x6eb615
{
Step s(m,0x6eb615,2);
s.retire();
goto L6eb620;
}
L6eb620:
// guest 0x6eb620
{
Step s(m,0x6eb620,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x6eb624
{
Step s(m,0x6eb624,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,s.reg(8,1),8));
s.set_flag(516,((t3^s.reg(8,1)^(t3-s.reg(8,1)))>>4)&1);
s.set_flag(523,sborrow(t3,s.reg(8,1),8));
[[maybe_unused]] const Word t6=sub(t3,s.reg(8,1),8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x6eb627
{
Step s(m,0x6eb627,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6df;
}
// guest 0x6eb62d
{
Step s(m,0x6eb62d,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb630
{
Step s(m,0x6eb630,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(8,1,t3);
s.retire();
}
// guest 0x6eb634
{
Step s(m,0x6eb634,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(s.reg(8,1),t4,8));
s.set_flag(516,((s.reg(8,1)^t4^(s.reg(8,1)-t4))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t4,8));
[[maybe_unused]] const Word t7=sub(s.reg(8,1),t4,8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x6eb638
{
Step s(m,0x6eb638,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6df;
}
// guest 0x6eb63e
{
Step s(m,0x6eb63e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xfffffffeu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb641
{
Step s(m,0x6eb641,3);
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
// guest 0x6eb644
{
Step s(m,0x6eb644,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb647
{
Step s(m,0x6eb647,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
// guest 0x6eb64b
{
Step s(m,0x6eb64b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6eb664;
}
// guest 0x6eb64d
{
Step s(m,0x6eb64d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L6eb650:
// guest 0x6eb650
{
Step s(m,0x6eb650,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x6eb652
{
Step s(m,0x6eb652,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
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
// guest 0x6eb654
{
Step s(m,0x6eb654,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb668;
}
// guest 0x6eb656
{
Step s(m,0x6eb656,3);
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
// guest 0x6eb659
{
Step s(m,0x6eb659,3);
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
// guest 0x6eb65c
{
Step s(m,0x6eb65c,3);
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
// guest 0x6eb65f
{
Step s(m,0x6eb65f,3);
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
// guest 0x6eb662
{
Step s(m,0x6eb662,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb650;
}
L6eb664:
// guest 0x6eb664
{
Step s(m,0x6eb664,2);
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
// guest 0x6eb666
{
Step s(m,0x6eb666,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb6cd;
}
L6eb668:
// guest 0x6eb668
{
Step s(m,0x6eb668,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb66b
{
Step s(m,0x6eb66b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb66e
{
Step s(m,0x6eb66e,2);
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
// guest 0x6eb670
{
Step s(m,0x6eb670,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6b7;
}
// guest 0x6eb672
{
Step s(m,0x6eb672,3);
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
// guest 0x6eb675
{
Step s(m,0x6eb675,3);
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
// guest 0x6eb678
{
Step s(m,0x6eb678,3);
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
// guest 0x6eb67b
{
Step s(m,0x6eb67b,2);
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
// guest 0x6eb67d
{
Step s(m,0x6eb67d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb6c9;
}
// guest 0x6eb67f
{
Step s(m,0x6eb67f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb682
{
Step s(m,0x6eb682,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb685
{
Step s(m,0x6eb685,2);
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
// guest 0x6eb687
{
Step s(m,0x6eb687,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6b7;
}
// guest 0x6eb689
{
Step s(m,0x6eb689,3);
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
// guest 0x6eb68c
{
Step s(m,0x6eb68c,3);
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
// guest 0x6eb68f
{
Step s(m,0x6eb68f,3);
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
// guest 0x6eb692
{
Step s(m,0x6eb692,2);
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
// guest 0x6eb694
{
Step s(m,0x6eb694,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb6c9;
}
// guest 0x6eb696
{
Step s(m,0x6eb696,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb699
{
Step s(m,0x6eb699,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb69c
{
Step s(m,0x6eb69c,2);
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
// guest 0x6eb69e
{
Step s(m,0x6eb69e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb6b7;
}
// guest 0x6eb6a0
{
Step s(m,0x6eb6a0,3);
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
// guest 0x6eb6a3
{
Step s(m,0x6eb6a3,3);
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
// guest 0x6eb6a6
{
Step s(m,0x6eb6a6,3);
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
// guest 0x6eb6a9
{
Step s(m,0x6eb6a9,2);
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
// guest 0x6eb6ab
{
Step s(m,0x6eb6ab,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb6c9;
}
// guest 0x6eb6ad
{
Step s(m,0x6eb6ad,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb6b0
{
Step s(m,0x6eb6b0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb6b3
{
Step s(m,0x6eb6b3,2);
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
// guest 0x6eb6b5
{
Step s(m,0x6eb6b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb6c9;
}
L6eb6b7:
// guest 0x6eb6b7
{
Step s(m,0x6eb6b7,2);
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
// guest 0x6eb6b9
{
Step s(m,0x6eb6b9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb6bd
{
Step s(m,0x6eb6bd,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x6eb6c2
{
Step s(m,0x6eb6c2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb6cf;
}
// guest 0x6eb6c4
{
Step s(m,0x6eb6c4,3);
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
// guest 0x6eb6c7
{
Step s(m,0x6eb6c7,2);
s.retire();
goto L6eb6cf;
}
L6eb6c9:
// guest 0x6eb6c9
{
Step s(m,0x6eb6c9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6eb6cd:
// guest 0x6eb6cd
{
Step s(m,0x6eb6cd,2);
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
L6eb6cf:
// guest 0x6eb6cf
{
Step s(m,0x6eb6cf,2);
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
// guest 0x6eb6d1
{
Step s(m,0x6eb6d1,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7d1;
}
// guest 0x6eb6d7
{
Step s(m,0x6eb6d7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb6db
{
Step s(m,0x6eb6db,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L6eb6df:
// guest 0x6eb6df
{
Step s(m,0x6eb6df,3);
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
// guest 0x6eb6e2
{
Step s(m,0x6eb6e2,2);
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
// guest 0x6eb6e4
{
Step s(m,0x6eb6e4,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb620;
}
// guest 0x6eb6ea
{
Step s(m,0x6eb6ea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb6eb
{
Step s(m,0x6eb6eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb6ec
{
Step s(m,0x6eb6ec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb6ed
{
Step s(m,0x6eb6ed,3);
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
// guest 0x6eb6f0
{
Step s(m,0x6eb6f0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb6f1
{
Step s(m,0x6eb6f1,3);
return s.ret(16);
}
L6eb6f4:
// guest 0x6eb6f4
{
Step s(m,0x6eb6f4,2);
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
// guest 0x6eb6f6
{
Step s(m,0x6eb6f6,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb7ce;
}
// guest 0x6eb6fc
{
Step s(m,0x6eb6fc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x6eb6fe
{
Step s(m,0x6eb6fe,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.store(t0,1,t1);
s.retire();
}
L6eb702:
// guest 0x6eb702
{
Step s(m,0x6eb702,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x6eb706
{
Step s(m,0x6eb706,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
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
// guest 0x6eb709
{
Step s(m,0x6eb709,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb7bf;
}
// guest 0x6eb70f
{
Step s(m,0x6eb70f,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb712
{
Step s(m,0x6eb712,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(4,1,t3);
s.retire();
}
// guest 0x6eb716
{
Step s(m,0x6eb716,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(s.reg(4,1),t4,8));
s.set_flag(516,((s.reg(4,1)^t4^(s.reg(4,1)-t4))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,1),t4,8));
[[maybe_unused]] const Word t7=sub(s.reg(4,1),t4,8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x6eb71a
{
Step s(m,0x6eb71a,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb7bf;
}
// guest 0x6eb720
{
Step s(m,0x6eb720,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xfffffffeu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb723
{
Step s(m,0x6eb723,3);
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
// guest 0x6eb726
{
Step s(m,0x6eb726,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb729
{
Step s(m,0x6eb729,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
// guest 0x6eb72d
{
Step s(m,0x6eb72d,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6eb744;
}
// guest 0x6eb72f
{
Step s(m,0x6eb72f,1);
s.retire();
}
L6eb730:
// guest 0x6eb730
{
Step s(m,0x6eb730,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(12,4,t0);
s.retire();
}
// guest 0x6eb732
{
Step s(m,0x6eb732,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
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
// guest 0x6eb734
{
Step s(m,0x6eb734,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb748;
}
// guest 0x6eb736
{
Step s(m,0x6eb736,3);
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
// guest 0x6eb739
{
Step s(m,0x6eb739,3);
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
// guest 0x6eb73c
{
Step s(m,0x6eb73c,3);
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
// guest 0x6eb73f
{
Step s(m,0x6eb73f,3);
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
// guest 0x6eb742
{
Step s(m,0x6eb742,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb730;
}
L6eb744:
// guest 0x6eb744
{
Step s(m,0x6eb744,2);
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
// guest 0x6eb746
{
Step s(m,0x6eb746,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7ad;
}
L6eb748:
// guest 0x6eb748
{
Step s(m,0x6eb748,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb74b
{
Step s(m,0x6eb74b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb74e
{
Step s(m,0x6eb74e,2);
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
// guest 0x6eb750
{
Step s(m,0x6eb750,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb797;
}
// guest 0x6eb752
{
Step s(m,0x6eb752,3);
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
// guest 0x6eb755
{
Step s(m,0x6eb755,3);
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
// guest 0x6eb758
{
Step s(m,0x6eb758,3);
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
// guest 0x6eb75b
{
Step s(m,0x6eb75b,2);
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
// guest 0x6eb75d
{
Step s(m,0x6eb75d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7a9;
}
// guest 0x6eb75f
{
Step s(m,0x6eb75f,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb762
{
Step s(m,0x6eb762,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb765
{
Step s(m,0x6eb765,2);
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
// guest 0x6eb767
{
Step s(m,0x6eb767,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb797;
}
// guest 0x6eb769
{
Step s(m,0x6eb769,3);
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
// guest 0x6eb76c
{
Step s(m,0x6eb76c,3);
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
// guest 0x6eb76f
{
Step s(m,0x6eb76f,3);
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
// guest 0x6eb772
{
Step s(m,0x6eb772,2);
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
// guest 0x6eb774
{
Step s(m,0x6eb774,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7a9;
}
// guest 0x6eb776
{
Step s(m,0x6eb776,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb779
{
Step s(m,0x6eb779,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb77c
{
Step s(m,0x6eb77c,2);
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
// guest 0x6eb77e
{
Step s(m,0x6eb77e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb797;
}
// guest 0x6eb780
{
Step s(m,0x6eb780,3);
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
// guest 0x6eb783
{
Step s(m,0x6eb783,3);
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
// guest 0x6eb786
{
Step s(m,0x6eb786,3);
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
// guest 0x6eb789
{
Step s(m,0x6eb789,2);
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
// guest 0x6eb78b
{
Step s(m,0x6eb78b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7a9;
}
// guest 0x6eb78d
{
Step s(m,0x6eb78d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(8,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb790
{
Step s(m,0x6eb790,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb793
{
Step s(m,0x6eb793,2);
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
// guest 0x6eb795
{
Step s(m,0x6eb795,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb7a9;
}
L6eb797:
// guest 0x6eb797
{
Step s(m,0x6eb797,2);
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
// guest 0x6eb799
{
Step s(m,0x6eb799,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb79d
{
Step s(m,0x6eb79d,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x6eb7a2
{
Step s(m,0x6eb7a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb7af;
}
// guest 0x6eb7a4
{
Step s(m,0x6eb7a4,3);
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
// guest 0x6eb7a7
{
Step s(m,0x6eb7a7,2);
s.retire();
goto L6eb7af;
}
L6eb7a9:
// guest 0x6eb7a9
{
Step s(m,0x6eb7a9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6eb7ad:
// guest 0x6eb7ad
{
Step s(m,0x6eb7ad,2);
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
L6eb7af:
// guest 0x6eb7af
{
Step s(m,0x6eb7af,2);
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
// guest 0x6eb7b1
{
Step s(m,0x6eb7b1,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb5f4;
}
// guest 0x6eb7b7
{
Step s(m,0x6eb7b7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb7bb
{
Step s(m,0x6eb7bb,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L6eb7bf:
// guest 0x6eb7bf
{
Step s(m,0x6eb7bf,3);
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
// guest 0x6eb7c2
{
Step s(m,0x6eb7c2,2);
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
// guest 0x6eb7c4
{
Step s(m,0x6eb7c4,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb7c8
{
Step s(m,0x6eb7c8,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb702;
}
L6eb7ce:
// guest 0x6eb7ce
{
Step s(m,0x6eb7ce,3);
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
L6eb7d1:
// guest 0x6eb7d1
{
Step s(m,0x6eb7d1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb7d2
{
Step s(m,0x6eb7d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb7d3
{
Step s(m,0x6eb7d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb7d4
{
Step s(m,0x6eb7d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6eb7d5
{
Step s(m,0x6eb7d5,3);
return s.ret(16);
}
}
Transfer fn_6eb7e0(Machine& m,u32 pc){
switch(pc){
case 0x6eb7e0:goto L6eb7e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eb7e0:
// guest 0x6eb7e0
{
Step s(m,0x6eb7e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb7e1
{
Step s(m,0x6eb7e1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb7e2
{
Step s(m,0x6eb7e2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb7e6
{
Step s(m,0x6eb7e6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb7e7
{
Step s(m,0x6eb7e7,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb7eb
{
Step s(m,0x6eb7eb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eb7ec
{
Step s(m,0x6eb7ec,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb7f0
{
Step s(m,0x6eb7f0,2);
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
// guest 0x6eb7f2
{
Step s(m,0x6eb7f2,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb7fa
{
Step s(m,0x6eb7fa,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb80a;
}
// guest 0x6eb7fc
{
Step s(m,0x6eb7fc,2);
s.set_flag(512,carry(s.reg(28,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(4,4)^(s.reg(28,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),s.reg(4,4),32));
s.put(28,4,add(s.reg(28,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb7fe
{
Step s(m,0x6eb7fe,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb802
{
Step s(m,0x6eb802,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb80a;
}
// guest 0x6eb804
{
Step s(m,0x6eb804,2);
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
// guest 0x6eb806
{
Step s(m,0x6eb806,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
L6eb80a:
// guest 0x6eb80a
{
Step s(m,0x6eb80a,2);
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
// guest 0x6eb80c
{
Step s(m,0x6eb80c,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb812;
}
// guest 0x6eb80e
{
Step s(m,0x6eb80e,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x6eb810
{
Step s(m,0x6eb810,2);
s.retire();
goto L6eb81c;
}
L6eb812:
// guest 0x6eb812
{
Step s(m,0x6eb812,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eb814
{
Step s(m,0x6eb814,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb81c;
}
// guest 0x6eb816
{
Step s(m,0x6eb816,2);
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
// guest 0x6eb818
{
Step s(m,0x6eb818,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb81c;
}
// guest 0x6eb81a
{
Step s(m,0x6eb81a,2);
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
L6eb81c:
// guest 0x6eb81c
{
Step s(m,0x6eb81c,2);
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
// guest 0x6eb81e
{
Step s(m,0x6eb81e,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6eb822
{
Step s(m,0x6eb822,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eba3d;
}
// guest 0x6eb828
{
Step s(m,0x6eb828,2);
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
// guest 0x6eb82a
{
Step s(m,0x6eb82a,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eba3d;
}
// guest 0x6eb830
{
Step s(m,0x6eb830,2);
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
// guest 0x6eb832
{
Step s(m,0x6eb832,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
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
// guest 0x6eb837
{
Step s(m,0x6eb837,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb942;
}
// guest 0x6eb83d
{
Step s(m,0x6eb83d,2);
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
// guest 0x6eb83f
{
Step s(m,0x6eb83f,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eba32;
}
// guest 0x6eb845
{
Step s(m,0x6eb845,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6eb848
{
Step s(m,0x6eb848,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x6eb84c
{
Step s(m,0x6eb84c,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6eb850:
// guest 0x6eb850
{
Step s(m,0x6eb850,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x6eb854
{
Step s(m,0x6eb854,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,s.reg(8,1),8));
s.set_flag(516,((t3^s.reg(8,1)^(t3-s.reg(8,1)))>>4)&1);
s.set_flag(523,sborrow(t3,s.reg(8,1),8));
[[maybe_unused]] const Word t6=sub(t3,s.reg(8,1),8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x6eb857
{
Step s(m,0x6eb857,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb92c;
}
// guest 0x6eb85d
{
Step s(m,0x6eb85d,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb860
{
Step s(m,0x6eb860,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(8,1,t3);
s.retire();
}
// guest 0x6eb864
{
Step s(m,0x6eb864,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(s.reg(8,1),t4,8));
s.set_flag(516,((s.reg(8,1)^t4^(s.reg(8,1)-t4))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t4,8));
[[maybe_unused]] const Word t7=sub(s.reg(8,1),t4,8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x6eb868
{
Step s(m,0x6eb868,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb92c;
}
// guest 0x6eb86e
{
Step s(m,0x6eb86e,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xfffffffeu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb871
{
Step s(m,0x6eb871,3);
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
// guest 0x6eb874
{
Step s(m,0x6eb874,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb877
{
Step s(m,0x6eb877,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
// guest 0x6eb87b
{
Step s(m,0x6eb87b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6eb894;
}
// guest 0x6eb87d
{
Step s(m,0x6eb87d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L6eb880:
// guest 0x6eb880
{
Step s(m,0x6eb880,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(20,4,t0);
s.retire();
}
// guest 0x6eb882
{
Step s(m,0x6eb882,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(20,4),t1,32));
s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(20,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6eb884
{
Step s(m,0x6eb884,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb898;
}
// guest 0x6eb886
{
Step s(m,0x6eb886,3);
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
// guest 0x6eb889
{
Step s(m,0x6eb889,3);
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
// guest 0x6eb88c
{
Step s(m,0x6eb88c,3);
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
// guest 0x6eb88f
{
Step s(m,0x6eb88f,3);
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
// guest 0x6eb892
{
Step s(m,0x6eb892,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb880;
}
L6eb894:
// guest 0x6eb894
{
Step s(m,0x6eb894,2);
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
// guest 0x6eb896
{
Step s(m,0x6eb896,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb8fd;
}
L6eb898:
// guest 0x6eb898
{
Step s(m,0x6eb898,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb89b
{
Step s(m,0x6eb89b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb89e
{
Step s(m,0x6eb89e,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb8a0
{
Step s(m,0x6eb8a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb8e7;
}
// guest 0x6eb8a2
{
Step s(m,0x6eb8a2,3);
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
// guest 0x6eb8a5
{
Step s(m,0x6eb8a5,3);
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
// guest 0x6eb8a8
{
Step s(m,0x6eb8a8,3);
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
// guest 0x6eb8ab
{
Step s(m,0x6eb8ab,2);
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
// guest 0x6eb8ad
{
Step s(m,0x6eb8ad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb8f9;
}
// guest 0x6eb8af
{
Step s(m,0x6eb8af,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8b2
{
Step s(m,0x6eb8b2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8b5
{
Step s(m,0x6eb8b5,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb8b7
{
Step s(m,0x6eb8b7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb8e7;
}
// guest 0x6eb8b9
{
Step s(m,0x6eb8b9,3);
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
// guest 0x6eb8bc
{
Step s(m,0x6eb8bc,3);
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
// guest 0x6eb8bf
{
Step s(m,0x6eb8bf,3);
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
// guest 0x6eb8c2
{
Step s(m,0x6eb8c2,2);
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
// guest 0x6eb8c4
{
Step s(m,0x6eb8c4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb8f9;
}
// guest 0x6eb8c6
{
Step s(m,0x6eb8c6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8c9
{
Step s(m,0x6eb8c9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8cc
{
Step s(m,0x6eb8cc,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb8ce
{
Step s(m,0x6eb8ce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb8e7;
}
// guest 0x6eb8d0
{
Step s(m,0x6eb8d0,3);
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
// guest 0x6eb8d3
{
Step s(m,0x6eb8d3,3);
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
// guest 0x6eb8d6
{
Step s(m,0x6eb8d6,3);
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
// guest 0x6eb8d9
{
Step s(m,0x6eb8d9,2);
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
// guest 0x6eb8db
{
Step s(m,0x6eb8db,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb8f9;
}
// guest 0x6eb8dd
{
Step s(m,0x6eb8dd,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8e0
{
Step s(m,0x6eb8e0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb8e3
{
Step s(m,0x6eb8e3,2);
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
// guest 0x6eb8e5
{
Step s(m,0x6eb8e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb8f9;
}
L6eb8e7:
// guest 0x6eb8e7
{
Step s(m,0x6eb8e7,2);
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
// guest 0x6eb8e9
{
Step s(m,0x6eb8e9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb8ed
{
Step s(m,0x6eb8ed,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x6eb8f2
{
Step s(m,0x6eb8f2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb8ff;
}
// guest 0x6eb8f4
{
Step s(m,0x6eb8f4,3);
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
// guest 0x6eb8f7
{
Step s(m,0x6eb8f7,2);
s.retire();
goto L6eb8ff;
}
L6eb8f9:
// guest 0x6eb8f9
{
Step s(m,0x6eb8f9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6eb8fd:
// guest 0x6eb8fd
{
Step s(m,0x6eb8fd,2);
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
L6eb8ff:
// guest 0x6eb8ff
{
Step s(m,0x6eb8ff,2);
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
// guest 0x6eb901
{
Step s(m,0x6eb901,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb924;
}
// guest 0x6eb903
{
Step s(m,0x6eb903,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb907
{
Step s(m,0x6eb907,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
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
// guest 0x6eb90c
{
Step s(m,0x6eb90c,3);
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
// guest 0x6eb90f
{
Step s(m,0x6eb90f,2);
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
// guest 0x6eb911
{
Step s(m,0x6eb911,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eb915
{
Step s(m,0x6eb915,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eba32;
}
// guest 0x6eb91b
{
Step s(m,0x6eb91b,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x6eb920
{
Step s(m,0x6eb920,2);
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
// guest 0x6eb922
{
Step s(m,0x6eb922,2);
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
L6eb924:
// guest 0x6eb924
{
Step s(m,0x6eb924,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb928
{
Step s(m,0x6eb928,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
L6eb92c:
// guest 0x6eb92c
{
Step s(m,0x6eb92c,3);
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
// guest 0x6eb92f
{
Step s(m,0x6eb92f,2);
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
// guest 0x6eb931
{
Step s(m,0x6eb931,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb850;
}
// guest 0x6eb937
{
Step s(m,0x6eb937,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eb93b
{
Step s(m,0x6eb93b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb93c
{
Step s(m,0x6eb93c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eb93d
{
Step s(m,0x6eb93d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eb93e
{
Step s(m,0x6eb93e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb93f
{
Step s(m,0x6eb93f,3);
return s.ret(20);
}
L6eb942:
// guest 0x6eb942
{
Step s(m,0x6eb942,2);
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
// guest 0x6eb944
{
Step s(m,0x6eb944,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eba32;
}
// guest 0x6eb94a
{
Step s(m,0x6eb94a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6eb94d
{
Step s(m,0x6eb94d,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
L6eb951:
// guest 0x6eb951
{
Step s(m,0x6eb951,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(8,1,t1);
s.retire();
}
// guest 0x6eb955
{
Step s(m,0x6eb955,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,s.reg(8,1),8));
s.set_flag(516,((t3^s.reg(8,1)^(t3-s.reg(8,1)))>>4)&1);
s.set_flag(523,sborrow(t3,s.reg(8,1),8));
[[maybe_unused]] const Word t6=sub(t3,s.reg(8,1),8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x6eb958
{
Step s(m,0x6eb958,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eba23;
}
// guest 0x6eb95e
{
Step s(m,0x6eb95e,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eb961
{
Step s(m,0x6eb961,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
s.put(8,1,t3);
s.retire();
}
// guest 0x6eb965
{
Step s(m,0x6eb965,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,1);
[[maybe_unused]] const Word t4=t3;
s.set_flag(512,less(s.reg(8,1),t4,8));
s.set_flag(516,((s.reg(8,1)^t4^(s.reg(8,1)-t4))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t4,8));
[[maybe_unused]] const Word t7=sub(s.reg(8,1),t4,8);
s.set_flag(519,sless(t7,0x0u,8));
s.set_flag(518,equal(t7,0x0u,8));
[[maybe_unused]] const Word t10=bit_and(t7,0xffu,8);
[[maybe_unused]] const Word t11=popcount(t10,8);
[[maybe_unused]] const Word t12=bit_and(t11,0x1u,8);
s.set_flag(514,equal(t12,0x0u,8));
s.retire();
}
// guest 0x6eb969
{
Step s(m,0x6eb969,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eba23;
}
// guest 0x6eb96f
{
Step s(m,0x6eb96f,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xfffffffeu,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6eb972
{
Step s(m,0x6eb972,3);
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
// guest 0x6eb975
{
Step s(m,0x6eb975,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6eb978
{
Step s(m,0x6eb978,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(24,4,t2);
s.retire();
}
// guest 0x6eb97c
{
Step s(m,0x6eb97c,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6eb994;
}
// guest 0x6eb97e
{
Step s(m,0x6eb97e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L6eb980:
// guest 0x6eb980
{
Step s(m,0x6eb980,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(20,4,t0);
s.retire();
}
// guest 0x6eb982
{
Step s(m,0x6eb982,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(20,4),t1,32));
s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(20,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6eb984
{
Step s(m,0x6eb984,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb998;
}
// guest 0x6eb986
{
Step s(m,0x6eb986,3);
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
// guest 0x6eb989
{
Step s(m,0x6eb989,3);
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
// guest 0x6eb98c
{
Step s(m,0x6eb98c,3);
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
// guest 0x6eb98f
{
Step s(m,0x6eb98f,3);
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
// guest 0x6eb992
{
Step s(m,0x6eb992,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb980;
}
L6eb994:
// guest 0x6eb994
{
Step s(m,0x6eb994,2);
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
// guest 0x6eb996
{
Step s(m,0x6eb996,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb9fd;
}
L6eb998:
// guest 0x6eb998
{
Step s(m,0x6eb998,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb99b
{
Step s(m,0x6eb99b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb99e
{
Step s(m,0x6eb99e,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb9a0
{
Step s(m,0x6eb9a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb9e7;
}
// guest 0x6eb9a2
{
Step s(m,0x6eb9a2,3);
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
// guest 0x6eb9a5
{
Step s(m,0x6eb9a5,3);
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
// guest 0x6eb9a8
{
Step s(m,0x6eb9a8,3);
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
// guest 0x6eb9ab
{
Step s(m,0x6eb9ab,2);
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
// guest 0x6eb9ad
{
Step s(m,0x6eb9ad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb9f9;
}
// guest 0x6eb9af
{
Step s(m,0x6eb9af,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9b2
{
Step s(m,0x6eb9b2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9b5
{
Step s(m,0x6eb9b5,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb9b7
{
Step s(m,0x6eb9b7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb9e7;
}
// guest 0x6eb9b9
{
Step s(m,0x6eb9b9,3);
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
// guest 0x6eb9bc
{
Step s(m,0x6eb9bc,3);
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
// guest 0x6eb9bf
{
Step s(m,0x6eb9bf,3);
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
// guest 0x6eb9c2
{
Step s(m,0x6eb9c2,2);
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
// guest 0x6eb9c4
{
Step s(m,0x6eb9c4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb9f9;
}
// guest 0x6eb9c6
{
Step s(m,0x6eb9c6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(20,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9c9
{
Step s(m,0x6eb9c9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9cc
{
Step s(m,0x6eb9cc,2);
s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eb9ce
{
Step s(m,0x6eb9ce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eb9e7;
}
// guest 0x6eb9d0
{
Step s(m,0x6eb9d0,3);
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
// guest 0x6eb9d3
{
Step s(m,0x6eb9d3,3);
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
// guest 0x6eb9d6
{
Step s(m,0x6eb9d6,3);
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
// guest 0x6eb9d9
{
Step s(m,0x6eb9d9,2);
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
// guest 0x6eb9db
{
Step s(m,0x6eb9db,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb9f9;
}
// guest 0x6eb9dd
{
Step s(m,0x6eb9dd,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(4,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9e0
{
Step s(m,0x6eb9e0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6eb9e3
{
Step s(m,0x6eb9e3,2);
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
// guest 0x6eb9e5
{
Step s(m,0x6eb9e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6eb9f9;
}
L6eb9e7:
// guest 0x6eb9e7
{
Step s(m,0x6eb9e7,2);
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
// guest 0x6eb9e9
{
Step s(m,0x6eb9e9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6eb9ed
{
Step s(m,0x6eb9ed,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x6eb9f2
{
Step s(m,0x6eb9f2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6eb9ff;
}
// guest 0x6eb9f4
{
Step s(m,0x6eb9f4,3);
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
// guest 0x6eb9f7
{
Step s(m,0x6eb9f7,2);
s.retire();
goto L6eb9ff;
}
L6eb9f9:
// guest 0x6eb9f9
{
Step s(m,0x6eb9f9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6eb9fd:
// guest 0x6eb9fd
{
Step s(m,0x6eb9fd,2);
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
L6eb9ff:
// guest 0x6eb9ff
{
Step s(m,0x6eb9ff,2);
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
// guest 0x6eba01
{
Step s(m,0x6eba01,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eba1b;
}
// guest 0x6eba03
{
Step s(m,0x6eba03,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6eba07
{
Step s(m,0x6eba07,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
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
// guest 0x6eba0c
{
Step s(m,0x6eba0c,3);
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
// guest 0x6eba0f
{
Step s(m,0x6eba0f,2);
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
// guest 0x6eba11
{
Step s(m,0x6eba11,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eba15
{
Step s(m,0x6eba15,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eba32;
}
// guest 0x6eba17
{
Step s(m,0x6eba17,4);
[[maybe_unused]] const Word t0=add(0xffffffffu,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(28,4,t2);
s.retire();
}
L6eba1b:
// guest 0x6eba1b
{
Step s(m,0x6eba1b,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6eba1f
{
Step s(m,0x6eba1f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
L6eba23:
// guest 0x6eba23
{
Step s(m,0x6eba23,3);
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
// guest 0x6eba26
{
Step s(m,0x6eba26,2);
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
// guest 0x6eba28
{
Step s(m,0x6eba28,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6eba2c
{
Step s(m,0x6eba2c,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6eb951;
}
L6eba32:
// guest 0x6eba32
{
Step s(m,0x6eba32,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eba36
{
Step s(m,0x6eba36,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eba37
{
Step s(m,0x6eba37,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eba38
{
Step s(m,0x6eba38,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eba39
{
Step s(m,0x6eba39,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6eba3a
{
Step s(m,0x6eba3a,3);
return s.ret(20);
}
L6eba3d:
// guest 0x6eba3d
{
Step s(m,0x6eba3d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6eba40
{
Step s(m,0x6eba40,2);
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
// guest 0x6eba42
{
Step s(m,0x6eba42,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6eba46;
}
// guest 0x6eba44
{
Step s(m,0x6eba44,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
L6eba46:
// guest 0x6eba46
{
Step s(m,0x6eba46,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6eba47
{
Step s(m,0x6eba47,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6eba48
{
Step s(m,0x6eba48,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6eba49
{
Step s(m,0x6eba49,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6eba4a
{
Step s(m,0x6eba4a,3);
return s.ret(20);
}
}
Transfer fn_6eba50(Machine& m,u32 pc){
switch(pc){
case 0x6eba50:goto L6eba50;
case 0x6eba79:goto L6eba79;
case 0x6eba95:goto L6eba95;
case 0x6ebaac:goto L6ebaac;
case 0x6ebad2:goto L6ebad2;
default: throw Fault{Stop::unknown_pc,pc};
}
L6eba50:
// guest 0x6eba50
{
Step s(m,0x6eba50,3);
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
// guest 0x6eba53
{
Step s(m,0x6eba53,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba54
{
Step s(m,0x6eba54,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba55
{
Step s(m,0x6eba55,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba56
{
Step s(m,0x6eba56,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x6eba58
{
Step s(m,0x6eba58,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eba5c
{
Step s(m,0x6eba5c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6eba5f
{
Step s(m,0x6eba5f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba60
{
Step s(m,0x6eba60,2);
s.put(28,4,s.reg(8,4));
s.retire();
}
// guest 0x6eba62
{
Step s(m,0x6eba62,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eba65
{
Step s(m,0x6eba65,5);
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
// guest 0x6eba6a
{
Step s(m,0x6eba6a,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x6eba6c
{
Step s(m,0x6eba6c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebadf;
}
// guest 0x6eba6e
{
Step s(m,0x6eba6e,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba73
{
Step s(m,0x6eba73,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba74
{
Step s(m,0x6eba74,5);
return s.call(0x6eba50,0x6d5670,0x6eba79);
}
L6eba79:
// guest 0x6eba79
{
Step s(m,0x6eba79,3);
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
// guest 0x6eba7c
{
Step s(m,0x6eba7c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eba7e
{
Step s(m,0x6eba7e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebadf;
}
// guest 0x6eba80
{
Step s(m,0x6eba80,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6eba83
{
Step s(m,0x6eba83,5);
s.set_flag(512,less(s.reg(0,4),0xa23b20u,32));
s.set_flag(516,((s.reg(0,4)^0xa23b20u^(s.reg(0,4)-0xa23b20u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa23b20u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa23b20u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6eba88
{
Step s(m,0x6eba88,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebac0;
}
// guest 0x6eba8a
{
Step s(m,0x6eba8a,5);
[[maybe_unused]] const Word t0=0xa23b20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba8f
{
Step s(m,0x6eba8f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eba90
{
Step s(m,0x6eba90,5);
return s.call(0x6eba50,0x6d5670,0x6eba95);
}
L6eba95:
// guest 0x6eba95
{
Step s(m,0x6eba95,3);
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
// guest 0x6eba98
{
Step s(m,0x6eba98,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6eba9a
{
Step s(m,0x6eba9a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebac0;
}
// guest 0x6eba9c
{
Step s(m,0x6eba9c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ebaa0
{
Step s(m,0x6ebaa0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebaa1
{
Step s(m,0x6ebaa1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ebaa5
{
Step s(m,0x6ebaa5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebaa6
{
Step s(m,0x6ebaa6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebaa7
{
Step s(m,0x6ebaa7,5);
return s.call(0x6eba50,0x701880,0x6ebaac);
}
L6ebaac:
// guest 0x6ebaac
{
Step s(m,0x6ebaac,3);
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
// guest 0x6ebaaf
{
Step s(m,0x6ebaaf,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebab1
{
Step s(m,0x6ebab1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebaef;
}
// guest 0x6ebab3
{
Step s(m,0x6ebab3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebab4
{
Step s(m,0x6ebab4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebab5
{
Step s(m,0x6ebab5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ebab6
{
Step s(m,0x6ebab6,3);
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
// guest 0x6ebab9
{
Step s(m,0x6ebab9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebaba
{
Step s(m,0x6ebaba,3);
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
// guest 0x6ebabd
{
Step s(m,0x6ebabd,3);
return s.ret(8);
}
L6ebac0:
// guest 0x6ebac0
{
Step s(m,0x6ebac0,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebac4
{
Step s(m,0x6ebac4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebac8
{
Step s(m,0x6ebac8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebac9
{
Step s(m,0x6ebac9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebaca
{
Step s(m,0x6ebaca,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebacb
{
Step s(m,0x6ebacb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebacc
{
Step s(m,0x6ebacc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebacd
{
Step s(m,0x6ebacd,5);
return s.call(0x6eba50,0x7206b0,0x6ebad2);
}
L6ebad2:
// guest 0x6ebad2
{
Step s(m,0x6ebad2,3);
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
// guest 0x6ebad5
{
Step s(m,0x6ebad5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebad6
{
Step s(m,0x6ebad6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebad7
{
Step s(m,0x6ebad7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ebad8
{
Step s(m,0x6ebad8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebad9
{
Step s(m,0x6ebad9,3);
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
// guest 0x6ebadc
{
Step s(m,0x6ebadc,3);
return s.ret(8);
}
L6ebadf:
// guest 0x6ebadf
{
Step s(m,0x6ebadf,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebae2
{
Step s(m,0x6ebae2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ebae5
{
Step s(m,0x6ebae5,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebae9
{
Step s(m,0x6ebae9,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebaed
{
Step s(m,0x6ebaed,2);
s.retire();
goto L6ebaf3;
}
L6ebaef:
// guest 0x6ebaef
{
Step s(m,0x6ebaef,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L6ebaf3:
// guest 0x6ebaf3
{
Step s(m,0x6ebaf3,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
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
// guest 0x6ebaf5
{
Step s(m,0x6ebaf5,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ebafb;
}
// guest 0x6ebaf7
{
Step s(m,0x6ebaf7,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x6ebaf9
{
Step s(m,0x6ebaf9,2);
s.retire();
goto L6ebb01;
}
L6ebafb:
// guest 0x6ebafb
{
Step s(m,0x6ebafb,2);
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
// guest 0x6ebafd
{
Step s(m,0x6ebafd,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb07;
}
// guest 0x6ebaff
{
Step s(m,0x6ebaff,2);
s.set_flag(512,carry(s.reg(12,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(20,4)^(s.reg(12,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),s.reg(20,4),32));
s.put(12,4,add(s.reg(12,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L6ebb01:
// guest 0x6ebb01
{
Step s(m,0x6ebb01,2);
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
// guest 0x6ebb03
{
Step s(m,0x6ebb03,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb07;
}
// guest 0x6ebb05
{
Step s(m,0x6ebb05,2);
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
L6ebb07:
// guest 0x6ebb07
{
Step s(m,0x6ebb07,2);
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
// guest 0x6ebb09
{
Step s(m,0x6ebb09,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb11;
}
// guest 0x6ebb0b
{
Step s(m,0x6ebb0b,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(20,4)^(s.reg(24,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(20,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebb0d
{
Step s(m,0x6ebb0d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb11;
}
// guest 0x6ebb0f
{
Step s(m,0x6ebb0f,2);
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
L6ebb11:
// guest 0x6ebb11
{
Step s(m,0x6ebb11,5);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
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
// guest 0x6ebb16
{
Step s(m,0x6ebb16,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb2b;
}
// guest 0x6ebb18
{
Step s(m,0x6ebb18,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebb1b
{
Step s(m,0x6ebb1b,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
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
// guest 0x6ebb1d
{
Step s(m,0x6ebb1d,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ebb41;
}
L6ebb1f:
// guest 0x6ebb1f
{
Step s(m,0x6ebb1f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebb20
{
Step s(m,0x6ebb20,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebb21
{
Step s(m,0x6ebb21,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ebb22
{
Step s(m,0x6ebb22,2);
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
// guest 0x6ebb24
{
Step s(m,0x6ebb24,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebb25
{
Step s(m,0x6ebb25,3);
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
// guest 0x6ebb28
{
Step s(m,0x6ebb28,3);
return s.ret(8);
}
L6ebb2b:
// guest 0x6ebb2b
{
Step s(m,0x6ebb2b,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x6ebb2d
{
Step s(m,0x6ebb2d,2);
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
// guest 0x6ebb2f
{
Step s(m,0x6ebb2f,2);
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
// guest 0x6ebb31
{
Step s(m,0x6ebb31,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb1f;
}
// guest 0x6ebb33
{
Step s(m,0x6ebb33,2);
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
// guest 0x6ebb35
{
Step s(m,0x6ebb35,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6ebb1f;
}
// guest 0x6ebb37
{
Step s(m,0x6ebb37,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x6ebb39
{
Step s(m,0x6ebb39,2);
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
// guest 0x6ebb3b
{
Step s(m,0x6ebb3b,2);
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
// guest 0x6ebb3d
{
Step s(m,0x6ebb3d,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ebb41;
}
// guest 0x6ebb3f
{
Step s(m,0x6ebb3f,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
L6ebb41:
// guest 0x6ebb41
{
Step s(m,0x6ebb41,2);
s.set_flag(512,less(s.reg(12,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(24,4)^(s.reg(12,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),s.reg(24,4),32));
s.put(12,4,sub(s.reg(12,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebb43
{
Step s(m,0x6ebb43,2);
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
// guest 0x6ebb45
{
Step s(m,0x6ebb45,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb1f;
}
// guest 0x6ebb47
{
Step s(m,0x6ebb47,3);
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
// guest 0x6ebb4a
{
Step s(m,0x6ebb4a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebb4e
{
Step s(m,0x6ebb4e,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebb52
{
Step s(m,0x6ebb52,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x6ebb56
{
Step s(m,0x6ebb56,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6ebb6c;
}
L6ebb58:
// guest 0x6ebb58
{
Step s(m,0x6ebb58,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x6ebb5a
{
Step s(m,0x6ebb5a,2);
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
// guest 0x6ebb5c
{
Step s(m,0x6ebb5c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb70;
}
// guest 0x6ebb5e
{
Step s(m,0x6ebb5e,3);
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
// guest 0x6ebb61
{
Step s(m,0x6ebb61,3);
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
// guest 0x6ebb64
{
Step s(m,0x6ebb64,3);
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
// guest 0x6ebb67
{
Step s(m,0x6ebb67,3);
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
// guest 0x6ebb6a
{
Step s(m,0x6ebb6a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebb58;
}
L6ebb6c:
// guest 0x6ebb6c
{
Step s(m,0x6ebb6c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebb6e
{
Step s(m,0x6ebb6e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebbde;
}
L6ebb70:
// guest 0x6ebb70
{
Step s(m,0x6ebb70,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebb73
{
Step s(m,0x6ebb73,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebb76
{
Step s(m,0x6ebb76,2);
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
// guest 0x6ebb78
{
Step s(m,0x6ebb78,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebbbf;
}
// guest 0x6ebb7a
{
Step s(m,0x6ebb7a,3);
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
// guest 0x6ebb7d
{
Step s(m,0x6ebb7d,3);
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
// guest 0x6ebb80
{
Step s(m,0x6ebb80,3);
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
// guest 0x6ebb83
{
Step s(m,0x6ebb83,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebb85
{
Step s(m,0x6ebb85,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebbde;
}
// guest 0x6ebb87
{
Step s(m,0x6ebb87,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebb8a
{
Step s(m,0x6ebb8a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebb8d
{
Step s(m,0x6ebb8d,2);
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
// guest 0x6ebb8f
{
Step s(m,0x6ebb8f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebbbf;
}
// guest 0x6ebb91
{
Step s(m,0x6ebb91,3);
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
// guest 0x6ebb94
{
Step s(m,0x6ebb94,3);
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
// guest 0x6ebb97
{
Step s(m,0x6ebb97,3);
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
// guest 0x6ebb9a
{
Step s(m,0x6ebb9a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebb9c
{
Step s(m,0x6ebb9c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebbde;
}
// guest 0x6ebb9e
{
Step s(m,0x6ebb9e,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebba1
{
Step s(m,0x6ebba1,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(28,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebba4
{
Step s(m,0x6ebba4,2);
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
// guest 0x6ebba6
{
Step s(m,0x6ebba6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebbbf;
}
// guest 0x6ebba8
{
Step s(m,0x6ebba8,3);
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
// guest 0x6ebbab
{
Step s(m,0x6ebbab,3);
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
// guest 0x6ebbae
{
Step s(m,0x6ebbae,3);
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
// guest 0x6ebbb1
{
Step s(m,0x6ebbb1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebbb3
{
Step s(m,0x6ebbb3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebbde;
}
// guest 0x6ebbb5
{
Step s(m,0x6ebbb5,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebbb8
{
Step s(m,0x6ebbb8,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(0,4,zext(t0,8,32));
s.retire();
}
// guest 0x6ebbbb
{
Step s(m,0x6ebbbb,2);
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
// guest 0x6ebbbd
{
Step s(m,0x6ebbbd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebbde;
}
L6ebbbf:
// guest 0x6ebbbf
{
Step s(m,0x6ebbbf,2);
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
// guest 0x6ebbc1
{
Step s(m,0x6ebbc1,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6ebbc6
{
Step s(m,0x6ebbc6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6ebbe0;
}
// guest 0x6ebbc8
{
Step s(m,0x6ebbc8,3);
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
// guest 0x6ebbcb
{
Step s(m,0x6ebbcb,2);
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
// guest 0x6ebbcd
{
Step s(m,0x6ebbcd,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebbcf
{
Step s(m,0x6ebbcf,3);
s.put(4,1,s.flag(518));
s.retire();
}
// guest 0x6ebbd2
{
Step s(m,0x6ebbd2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebbd3
{
Step s(m,0x6ebbd3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebbd4
{
Step s(m,0x6ebbd4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ebbd5
{
Step s(m,0x6ebbd5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebbd6
{
Step s(m,0x6ebbd6,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x6ebbd8
{
Step s(m,0x6ebbd8,3);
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
// guest 0x6ebbdb
{
Step s(m,0x6ebbdb,3);
return s.ret(8);
}
L6ebbde:
// guest 0x6ebbde
{
Step s(m,0x6ebbde,2);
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
L6ebbe0:
// guest 0x6ebbe0
{
Step s(m,0x6ebbe0,2);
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
// guest 0x6ebbe2
{
Step s(m,0x6ebbe2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebbe4
{
Step s(m,0x6ebbe4,3);
s.put(4,1,s.flag(518));
s.retire();
}
// guest 0x6ebbe7
{
Step s(m,0x6ebbe7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebbe8
{
Step s(m,0x6ebbe8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebbe9
{
Step s(m,0x6ebbe9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ebbea
{
Step s(m,0x6ebbea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebbeb
{
Step s(m,0x6ebbeb,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x6ebbed
{
Step s(m,0x6ebbed,3);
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
// guest 0x6ebbf0
{
Step s(m,0x6ebbf0,3);
return s.ret(8);
}
}
Transfer fn_6ebc00(Machine& m,u32 pc){
switch(pc){
case 0x6ebc00:goto L6ebc00;
case 0x6ebc3a:goto L6ebc3a;
case 0x6ebc63:goto L6ebc63;
case 0x6ebc82:goto L6ebc82;
case 0x6ebc8d:goto L6ebc8d;
case 0x6ebcc3:goto L6ebcc3;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ebc00:
// guest 0x6ebc00
{
Step s(m,0x6ebc00,3);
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
// guest 0x6ebc03
{
Step s(m,0x6ebc03,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc04
{
Step s(m,0x6ebc04,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ebc08
{
Step s(m,0x6ebc08,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc09
{
Step s(m,0x6ebc09,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebc0d
{
Step s(m,0x6ebc0d,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc12
{
Step s(m,0x6ebc12,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ebc16
{
Step s(m,0x6ebc16,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc17
{
Step s(m,0x6ebc17,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc1c
{
Step s(m,0x6ebc1c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ebc20
{
Step s(m,0x6ebc20,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc21
{
Step s(m,0x6ebc21,5);
[[maybe_unused]] const Word t0=0x8d49e0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc26
{
Step s(m,0x6ebc26,2);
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
// guest 0x6ebc28
{
Step s(m,0x6ebc28,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc29
{
Step s(m,0x6ebc29,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebc2d
{
Step s(m,0x6ebc2d,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebc35
{
Step s(m,0x6ebc35,5);
return s.call(0x6ebc00,0x6e7cb0,0x6ebc3a);
}
L6ebc3a:
// guest 0x6ebc3a
{
Step s(m,0x6ebc3a,3);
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
// guest 0x6ebc3d
{
Step s(m,0x6ebc3d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebc3f
{
Step s(m,0x6ebc3f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebc48;
}
L6ebc41:
// guest 0x6ebc41
{
Step s(m,0x6ebc41,2);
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
// guest 0x6ebc43
{
Step s(m,0x6ebc43,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebc44
{
Step s(m,0x6ebc44,3);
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
// guest 0x6ebc47
{
Step s(m,0x6ebc47,1);
return s.ret(0);
}
L6ebc48:
// guest 0x6ebc48
{
Step s(m,0x6ebc48,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebc4c
{
Step s(m,0x6ebc4c,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa16588u,32));
s.set_flag(516,((t2^0xa16588u^(t2-0xa16588u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa16588u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa16588u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ebc53
{
Step s(m,0x6ebc53,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebc99;
}
// guest 0x6ebc55
{
Step s(m,0x6ebc55,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebc58
{
Step s(m,0x6ebc58,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc5d
{
Step s(m,0x6ebc5d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc5e
{
Step s(m,0x6ebc5e,5);
return s.call(0x6ebc00,0x6d5670,0x6ebc63);
}
L6ebc63:
// guest 0x6ebc63
{
Step s(m,0x6ebc63,3);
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
// guest 0x6ebc66
{
Step s(m,0x6ebc66,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebc68
{
Step s(m,0x6ebc68,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebc95;
}
// guest 0x6ebc6a
{
Step s(m,0x6ebc6a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebc6e
{
Step s(m,0x6ebc6e,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebc72
{
Step s(m,0x6ebc72,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebc76
{
Step s(m,0x6ebc76,2);
[[maybe_unused]] const Word t0=0xffffffffu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc78
{
Step s(m,0x6ebc78,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc79
{
Step s(m,0x6ebc79,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebc7d
{
Step s(m,0x6ebc7d,5);
return s.call(0x6ebc00,0x6eba50,0x6ebc82);
}
L6ebc82:
// guest 0x6ebc82
{
Step s(m,0x6ebc82,3);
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
// guest 0x6ebc85
{
Step s(m,0x6ebc85,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebc41;
}
// guest 0x6ebc87
{
Step s(m,0x6ebc87,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc88
{
Step s(m,0x6ebc88,5);
return s.call(0x6ebc00,0x6e5360,0x6ebc8d);
}
L6ebc8d:
// guest 0x6ebc8d
{
Step s(m,0x6ebc8d,3);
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
// guest 0x6ebc90
{
Step s(m,0x6ebc90,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebc91
{
Step s(m,0x6ebc91,3);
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
// guest 0x6ebc94
{
Step s(m,0x6ebc94,1);
return s.ret(0);
}
L6ebc95:
// guest 0x6ebc95
{
Step s(m,0x6ebc95,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L6ebc99:
// guest 0x6ebc99
{
Step s(m,0x6ebc99,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6ebc9c
{
Step s(m,0x6ebc9c,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc9d
{
Step s(m,0x6ebc9d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebc9e
{
Step s(m,0x6ebc9e,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ebcdb;
}
// guest 0x6ebca0
{
Step s(m,0x6ebca0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebca4
{
Step s(m,0x6ebca4,5);
s.put(24,4,0xcu);
s.retire();
}
// guest 0x6ebca9
{
Step s(m,0x6ebca9,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6ebcb0:
// guest 0x6ebcb0
{
Step s(m,0x6ebcb0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebcb4
{
Step s(m,0x6ebcb4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebcb8
{
Step s(m,0x6ebcb8,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(8,4,t2);
s.retire();
}
// guest 0x6ebcbb
{
Step s(m,0x6ebcbb,2);
[[maybe_unused]] const Word t0=0xffffffffu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebcbd
{
Step s(m,0x6ebcbd,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebcbe
{
Step s(m,0x6ebcbe,5);
return s.call(0x6ebc00,0x6eba50,0x6ebcc3);
}
L6ebcc3:
// guest 0x6ebcc3
{
Step s(m,0x6ebcc3,3);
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
// guest 0x6ebcc6
{
Step s(m,0x6ebcc6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebcee;
}
// guest 0x6ebcc8
{
Step s(m,0x6ebcc8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebcca
{
Step s(m,0x6ebcca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebcf7;
}
// guest 0x6ebccc
{
Step s(m,0x6ebccc,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebcd0
{
Step s(m,0x6ebcd0,3);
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
// guest 0x6ebcd3
{
Step s(m,0x6ebcd3,3);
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
// guest 0x6ebcd6
{
Step s(m,0x6ebcd6,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(28,4),t2,32));
s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ebcd9
{
Step s(m,0x6ebcd9,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebcb0;
}
L6ebcdb:
// guest 0x6ebcdb
{
Step s(m,0x6ebcdb,7);
s.set_flag(512,carry(s.load(0xa191d8u,4),0x1u,32));
s.set_flag(516,((s.load(0xa191d8u,4)^0x1u^(s.load(0xa191d8u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa191d8u,4),0x1u,32));
s.store(0xa191d8u,4,add(s.load(0xa191d8u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa191d8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa191d8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa191d8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebce2
{
Step s(m,0x6ebce2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebce3
{
Step s(m,0x6ebce3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebce4
{
Step s(m,0x6ebce4,5);
s.put(0,4,0xa191d8u);
s.retire();
}
// guest 0x6ebce9
{
Step s(m,0x6ebce9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebcea
{
Step s(m,0x6ebcea,3);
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
// guest 0x6ebced
{
Step s(m,0x6ebced,1);
return s.ret(0);
}
L6ebcee:
// guest 0x6ebcee
{
Step s(m,0x6ebcee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebcef
{
Step s(m,0x6ebcef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebcf0
{
Step s(m,0x6ebcf0,2);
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
// guest 0x6ebcf2
{
Step s(m,0x6ebcf2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebcf3
{
Step s(m,0x6ebcf3,3);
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
// guest 0x6ebcf6
{
Step s(m,0x6ebcf6,1);
return s.ret(0);
}
L6ebcf7:
// guest 0x6ebcf7
{
Step s(m,0x6ebcf7,7);
s.set_flag(512,carry(s.load(0xa191e4u,4),0x1u,32));
s.set_flag(516,((s.load(0xa191e4u,4)^0x1u^(s.load(0xa191e4u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa191e4u,4),0x1u,32));
s.store(0xa191e4u,4,add(s.load(0xa191e4u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa191e4u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa191e4u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa191e4u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebcfe
{
Step s(m,0x6ebcfe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebcff
{
Step s(m,0x6ebcff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebd00
{
Step s(m,0x6ebd00,5);
s.put(0,4,0xa191e4u);
s.retire();
}
// guest 0x6ebd05
{
Step s(m,0x6ebd05,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebd06
{
Step s(m,0x6ebd06,3);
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
// guest 0x6ebd09
{
Step s(m,0x6ebd09,1);
return s.ret(0);
}
}
Transfer fn_6ebd10(Machine& m,u32 pc){
switch(pc){
case 0x6ebd10:goto L6ebd10;
case 0x6ebd4a:goto L6ebd4a;
case 0x6ebd73:goto L6ebd73;
case 0x6ebd92:goto L6ebd92;
case 0x6ebd9d:goto L6ebd9d;
case 0x6ebdd3:goto L6ebdd3;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ebd10:
// guest 0x6ebd10
{
Step s(m,0x6ebd10,3);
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
// guest 0x6ebd13
{
Step s(m,0x6ebd13,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd14
{
Step s(m,0x6ebd14,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ebd18
{
Step s(m,0x6ebd18,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd19
{
Step s(m,0x6ebd19,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebd1d
{
Step s(m,0x6ebd1d,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd22
{
Step s(m,0x6ebd22,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ebd26
{
Step s(m,0x6ebd26,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd27
{
Step s(m,0x6ebd27,5);
[[maybe_unused]] const Word t0=0x707d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd2c
{
Step s(m,0x6ebd2c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ebd30
{
Step s(m,0x6ebd30,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd31
{
Step s(m,0x6ebd31,5);
[[maybe_unused]] const Word t0=0x8d49f4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd36
{
Step s(m,0x6ebd36,2);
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
// guest 0x6ebd38
{
Step s(m,0x6ebd38,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd39
{
Step s(m,0x6ebd39,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebd3d
{
Step s(m,0x6ebd3d,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ebd45
{
Step s(m,0x6ebd45,5);
return s.call(0x6ebd10,0x6e7cb0,0x6ebd4a);
}
L6ebd4a:
// guest 0x6ebd4a
{
Step s(m,0x6ebd4a,3);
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
// guest 0x6ebd4d
{
Step s(m,0x6ebd4d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebd4f
{
Step s(m,0x6ebd4f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebd58;
}
L6ebd51:
// guest 0x6ebd51
{
Step s(m,0x6ebd51,2);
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
// guest 0x6ebd53
{
Step s(m,0x6ebd53,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebd54
{
Step s(m,0x6ebd54,3);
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
// guest 0x6ebd57
{
Step s(m,0x6ebd57,1);
return s.ret(0);
}
L6ebd58:
// guest 0x6ebd58
{
Step s(m,0x6ebd58,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebd5c
{
Step s(m,0x6ebd5c,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa16588u,32));
s.set_flag(516,((t2^0xa16588u^(t2-0xa16588u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa16588u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa16588u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ebd63
{
Step s(m,0x6ebd63,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebda9;
}
// guest 0x6ebd65
{
Step s(m,0x6ebd65,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebd68
{
Step s(m,0x6ebd68,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd6d
{
Step s(m,0x6ebd6d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd6e
{
Step s(m,0x6ebd6e,5);
return s.call(0x6ebd10,0x6d5670,0x6ebd73);
}
L6ebd73:
// guest 0x6ebd73
{
Step s(m,0x6ebd73,3);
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
// guest 0x6ebd76
{
Step s(m,0x6ebd76,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebd78
{
Step s(m,0x6ebd78,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebda5;
}
// guest 0x6ebd7a
{
Step s(m,0x6ebd7a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebd7e
{
Step s(m,0x6ebd7e,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebd82
{
Step s(m,0x6ebd82,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebd86
{
Step s(m,0x6ebd86,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd88
{
Step s(m,0x6ebd88,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd89
{
Step s(m,0x6ebd89,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebd8d
{
Step s(m,0x6ebd8d,5);
return s.call(0x6ebd10,0x6eba50,0x6ebd92);
}
L6ebd92:
// guest 0x6ebd92
{
Step s(m,0x6ebd92,3);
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
// guest 0x6ebd95
{
Step s(m,0x6ebd95,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebd51;
}
// guest 0x6ebd97
{
Step s(m,0x6ebd97,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebd98
{
Step s(m,0x6ebd98,5);
return s.call(0x6ebd10,0x6e5360,0x6ebd9d);
}
L6ebd9d:
// guest 0x6ebd9d
{
Step s(m,0x6ebd9d,3);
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
// guest 0x6ebda0
{
Step s(m,0x6ebda0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebda1
{
Step s(m,0x6ebda1,3);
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
// guest 0x6ebda4
{
Step s(m,0x6ebda4,1);
return s.ret(0);
}
L6ebda5:
// guest 0x6ebda5
{
Step s(m,0x6ebda5,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L6ebda9:
// guest 0x6ebda9
{
Step s(m,0x6ebda9,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6ebdac
{
Step s(m,0x6ebdac,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebdad
{
Step s(m,0x6ebdad,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebdae
{
Step s(m,0x6ebdae,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ebdeb;
}
// guest 0x6ebdb0
{
Step s(m,0x6ebdb0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebdb4
{
Step s(m,0x6ebdb4,5);
s.put(24,4,0xcu);
s.retire();
}
// guest 0x6ebdb9
{
Step s(m,0x6ebdb9,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6ebdc0:
// guest 0x6ebdc0
{
Step s(m,0x6ebdc0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ebdc4
{
Step s(m,0x6ebdc4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ebdc8
{
Step s(m,0x6ebdc8,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(8,4,t2);
s.retire();
}
// guest 0x6ebdcb
{
Step s(m,0x6ebdcb,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebdcd
{
Step s(m,0x6ebdcd,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ebdce
{
Step s(m,0x6ebdce,5);
return s.call(0x6ebd10,0x6eba50,0x6ebdd3);
}
L6ebdd3:
// guest 0x6ebdd3
{
Step s(m,0x6ebdd3,3);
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
// guest 0x6ebdd6
{
Step s(m,0x6ebdd6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ebdfe;
}
// guest 0x6ebdd8
{
Step s(m,0x6ebdd8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ebdda
{
Step s(m,0x6ebdda,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebe07;
}
// guest 0x6ebddc
{
Step s(m,0x6ebddc,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ebde0
{
Step s(m,0x6ebde0,3);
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
// guest 0x6ebde3
{
Step s(m,0x6ebde3,3);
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
// guest 0x6ebde6
{
Step s(m,0x6ebde6,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(28,4),t2,32));
s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ebde9
{
Step s(m,0x6ebde9,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ebdc0;
}
L6ebdeb:
// guest 0x6ebdeb
{
Step s(m,0x6ebdeb,7);
s.set_flag(512,carry(s.load(0xa191d8u,4),0x1u,32));
s.set_flag(516,((s.load(0xa191d8u,4)^0x1u^(s.load(0xa191d8u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa191d8u,4),0x1u,32));
s.store(0xa191d8u,4,add(s.load(0xa191d8u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa191d8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa191d8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa191d8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebdf2
{
Step s(m,0x6ebdf2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebdf3
{
Step s(m,0x6ebdf3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebdf4
{
Step s(m,0x6ebdf4,5);
s.put(0,4,0xa191d8u);
s.retire();
}
// guest 0x6ebdf9
{
Step s(m,0x6ebdf9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebdfa
{
Step s(m,0x6ebdfa,3);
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
// guest 0x6ebdfd
{
Step s(m,0x6ebdfd,1);
return s.ret(0);
}
L6ebdfe:
// guest 0x6ebdfe
{
Step s(m,0x6ebdfe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebdff
{
Step s(m,0x6ebdff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebe00
{
Step s(m,0x6ebe00,2);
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
// guest 0x6ebe02
{
Step s(m,0x6ebe02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebe03
{
Step s(m,0x6ebe03,3);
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
// guest 0x6ebe06
{
Step s(m,0x6ebe06,1);
return s.ret(0);
}
L6ebe07:
// guest 0x6ebe07
{
Step s(m,0x6ebe07,7);
s.set_flag(512,carry(s.load(0xa191e4u,4),0x1u,32));
s.set_flag(516,((s.load(0xa191e4u,4)^0x1u^(s.load(0xa191e4u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa191e4u,4),0x1u,32));
s.store(0xa191e4u,4,add(s.load(0xa191e4u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa191e4u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa191e4u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa191e4u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ebe0e
{
Step s(m,0x6ebe0e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ebe0f
{
Step s(m,0x6ebe0f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ebe10
{
Step s(m,0x6ebe10,5);
s.put(0,4,0xa191e4u);
s.retire();
}
// guest 0x6ebe15
{
Step s(m,0x6ebe15,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ebe16
{
Step s(m,0x6ebe16,3);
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
// guest 0x6ebe19
{
Step s(m,0x6ebe19,1);
return s.ret(0);
}
}
Transfer fn_6ec6e0(Machine& m,u32 pc){
switch(pc){
case 0x6ec6e0:goto L6ec6e0;
case 0x6ec6fd:goto L6ec6fd;
case 0x6ec70c:goto L6ec70c;
case 0x6ec7a5:goto L6ec7a5;
case 0x6ec7d9:goto L6ec7d9;
case 0x6ec7fa:goto L6ec7fa;
case 0x6ec811:goto L6ec811;
case 0x6ec825:goto L6ec825;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ec6e0:
// guest 0x6ec6e0
{
Step s(m,0x6ec6e0,3);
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
// guest 0x6ec6e3
{
Step s(m,0x6ec6e3,5);
s.put(0,4,s.load(0xa14188u,4));
s.retire();
}
// guest 0x6ec6e8
{
Step s(m,0x6ec6e8,2);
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
// guest 0x6ec6ea
{
Step s(m,0x6ec6ea,4);
[[maybe_unused]] const Word t0=add(0x40u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ec6ee
{
Step s(m,0x6ec6ee,4);
[[maybe_unused]] const Word t0=add(0x54u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ec6f2
{
Step s(m,0x6ec6f2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec6f3
{
Step s(m,0x6ec6f3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec6f4
{
Step s(m,0x6ec6f4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec6f5
{
Step s(m,0x6ec6f5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec6f6
{
Step s(m,0x6ec6f6,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x6ec6f8
{
Step s(m,0x6ec6f8,5);
return s.call(0x6ec6e0,0x7051a0,0x6ec6fd);
}
L6ec6fd:
// guest 0x6ec6fd
{
Step s(m,0x6ec6fd,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6ec6ff
{
Step s(m,0x6ec6ff,3);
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
// guest 0x6ec702
{
Step s(m,0x6ec702,3);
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
// guest 0x6ec705
{
Step s(m,0x6ec705,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec720;
}
// guest 0x6ec707
{
Step s(m,0x6ec707,5);
return s.call(0x6ec6e0,0x6e0fc0,0x6ec70c);
}
L6ec70c:
// guest 0x6ec70c
{
Step s(m,0x6ec70c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec70e
{
Step s(m,0x6ec70e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec724;
}
// guest 0x6ec710
{
Step s(m,0x6ec710,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6ec715
{
Step s(m,0x6ec715,5);
[[maybe_unused]] const Word t0=0x8d4bbcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec71a
{
Step s(m,0x6ec71a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec71b
{
Step s(m,0x6ec71b,5);
s.retire();
goto L6ec80c;
}
L6ec720:
// guest 0x6ec720
{
Step s(m,0x6ec720,2);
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
// guest 0x6ec722
{
Step s(m,0x6ec722,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec72e;
}
L6ec724:
// guest 0x6ec724
{
Step s(m,0x6ec724,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x75u,32));
s.set_flag(516,((t0^0x75u^(t0-0x75u))>>4)&1);
s.set_flag(523,sborrow(t0,0x75u,32));
[[maybe_unused]] const Word t3=sub(t0,0x75u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec727
{
Step s(m,0x6ec727,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec76c;
}
// guest 0x6ec729
{
Step s(m,0x6ec729,5);
s.put(28,4,0x64u);
s.retire();
}
L6ec72e:
// guest 0x6ec72e
{
Step s(m,0x6ec72e,5);
s.put(20,4,0x8a698fu);
s.retire();
}
L6ec733:
// guest 0x6ec733
{
Step s(m,0x6ec733,4);
[[maybe_unused]] const Word t0=add(0x5cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ec737
{
Step s(m,0x6ec737,2);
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
// guest 0x6ec739
{
Step s(m,0x6ec739,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec747;
}
// guest 0x6ec73b
{
Step s(m,0x6ec73b,8);
[[maybe_unused]] const Word t0=add(0x5cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ec743
{
Step s(m,0x6ec743,4);
[[maybe_unused]] const Word t0=add(0x5cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
L6ec747:
// guest 0x6ec747
{
Step s(m,0x6ec747,4);
[[maybe_unused]] const Word t0=add(0x58u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ec74b
{
Step s(m,0x6ec74b,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x8u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec74e
{
Step s(m,0x6ec74e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec782;
}
// guest 0x6ec750
{
Step s(m,0x6ec750,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x78u,32));
s.set_flag(516,((t0^0x78u^(t0-0x78u))>>4)&1);
s.set_flag(523,sborrow(t0,0x78u,32));
[[maybe_unused]] const Word t3=sub(t0,0x78u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec753
{
Step s(m,0x6ec753,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec75a;
}
// guest 0x6ec755
{
Step s(m,0x6ec755,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x58u,32));
s.set_flag(516,((t0^0x58u^(t0-0x58u))>>4)&1);
s.set_flag(523,sborrow(t0,0x58u,32));
[[maybe_unused]] const Word t3=sub(t0,0x58u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec758
{
Step s(m,0x6ec758,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec782;
}
L6ec75a:
// guest 0x6ec75a
{
Step s(m,0x6ec75a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec75b
{
Step s(m,0x6ec75b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec75c
{
Step s(m,0x6ec75c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec75d
{
Step s(m,0x6ec75d,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec75e
{
Step s(m,0x6ec75e,5);
[[maybe_unused]] const Word t0=0x8d4bacu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec763
{
Step s(m,0x6ec763,2);
[[maybe_unused]] const Word t0=0x40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec765
{
Step s(m,0x6ec765,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ec769
{
Step s(m,0x6ec769,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec76a
{
Step s(m,0x6ec76a,2);
s.retire();
goto L6ec7a0;
}
L6ec76c:
// guest 0x6ec76c
{
Step s(m,0x6ec76c,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x78u,32));
s.set_flag(516,((t0^0x78u^(t0-0x78u))>>4)&1);
s.set_flag(523,sborrow(t0,0x78u,32));
[[maybe_unused]] const Word t3=sub(t0,0x78u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec76f
{
Step s(m,0x6ec76f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec77b;
}
// guest 0x6ec771
{
Step s(m,0x6ec771,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x58u,32));
s.set_flag(516,((t0^0x58u^(t0-0x58u))>>4)&1);
s.set_flag(523,sborrow(t0,0x58u,32));
[[maybe_unused]] const Word t3=sub(t0,0x58u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec774
{
Step s(m,0x6ec774,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec77b;
}
// guest 0x6ec776
{
Step s(m,0x6ec776,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x6fu,32));
s.set_flag(516,((t0^0x6fu^(t0-0x6fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x6fu,32));
[[maybe_unused]] const Word t3=sub(t0,0x6fu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec779
{
Step s(m,0x6ec779,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec72e;
}
L6ec77b:
// guest 0x6ec77b
{
Step s(m,0x6ec77b,5);
s.put(20,4,0x8d4ba8u);
s.retire();
}
// guest 0x6ec780
{
Step s(m,0x6ec780,2);
s.retire();
goto L6ec733;
}
L6ec782:
// guest 0x6ec782
{
Step s(m,0x6ec782,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec784
{
Step s(m,0x6ec784,5);
s.put(0,4,0x8d4b30u);
s.retire();
}
// guest 0x6ec789
{
Step s(m,0x6ec789,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec790;
}
// guest 0x6ec78b
{
Step s(m,0x6ec78b,5);
s.put(0,4,0x8a698fu);
s.retire();
}
L6ec790:
// guest 0x6ec790
{
Step s(m,0x6ec790,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec791
{
Step s(m,0x6ec791,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec792
{
Step s(m,0x6ec792,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec793
{
Step s(m,0x6ec793,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec794
{
Step s(m,0x6ec794,5);
[[maybe_unused]] const Word t0=0x8d4b98u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec799
{
Step s(m,0x6ec799,2);
[[maybe_unused]] const Word t0=0x40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec79b
{
Step s(m,0x6ec79b,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ec79f
{
Step s(m,0x6ec79f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6ec7a0:
// guest 0x6ec7a0
{
Step s(m,0x6ec7a0,5);
return s.call(0x6ec6e0,0x724fe0,0x6ec7a5);
}
L6ec7a5:
// guest 0x6ec7a5
{
Step s(m,0x6ec7a5,4);
[[maybe_unused]] const Word t0=add(0x70u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ec7a9
{
Step s(m,0x6ec7a9,3);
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
// guest 0x6ec7ac
{
Step s(m,0x6ec7ac,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0xeu,32));
s.set_flag(516,((t0^0xeu^(t0-0xeu))>>4)&1);
s.set_flag(523,sborrow(t0,0xeu,32));
[[maybe_unused]] const Word t3=sub(t0,0xeu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6ec7af
{
Step s(m,0x6ec7af,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec800;
}
// guest 0x6ec7b1
{
Step s(m,0x6ec7b1,4);
[[maybe_unused]] const Word t0=add(0x5cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ec7b5
{
Step s(m,0x6ec7b5,3);
s.set_flag(512,carry(s.reg(4,4),0x3u,32));
s.set_flag(516,((s.reg(4,4)^0x3u^(s.reg(4,4)+0x3u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x3u,32));
s.put(4,4,add(s.reg(4,4),0x3u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ec7b8
{
Step s(m,0x6ec7b8,2);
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
// guest 0x6ec7ba
{
Step s(m,0x6ec7ba,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec800;
}
// guest 0x6ec7bc
{
Step s(m,0x6ec7bc,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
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
// guest 0x6ec7c0
{
Step s(m,0x6ec7c0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec7cc;
}
// guest 0x6ec7c2
{
Step s(m,0x6ec7c2,2);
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
// guest 0x6ec7c4
{
Step s(m,0x6ec7c4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec7c5
{
Step s(m,0x6ec7c5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ec7c9
{
Step s(m,0x6ec7c9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec7ca
{
Step s(m,0x6ec7ca,2);
s.retire();
goto L6ec7d2;
}
L6ec7cc:
// guest 0x6ec7cc
{
Step s(m,0x6ec7cc,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec7cd
{
Step s(m,0x6ec7cd,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ec7d1
{
Step s(m,0x6ec7d1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6ec7d2:
// guest 0x6ec7d2
{
Step s(m,0x6ec7d2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec7d3
{
Step s(m,0x6ec7d3,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec7d4
{
Step s(m,0x6ec7d4,5);
return s.call(0x6ec6e0,0x724fe0,0x6ec7d9);
}
L6ec7d9:
// guest 0x6ec7d9
{
Step s(m,0x6ec7d9,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x6ec7db
{
Step s(m,0x6ec7db,3);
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
// guest 0x6ec7de
{
Step s(m,0x6ec7de,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
L6ec7e1:
// guest 0x6ec7e1
{
Step s(m,0x6ec7e1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x6ec7e3
{
Step s(m,0x6ec7e3,3);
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
// guest 0x6ec7e6
{
Step s(m,0x6ec7e6,2);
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
// guest 0x6ec7e8
{
Step s(m,0x6ec7e8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec7e1;
}
// guest 0x6ec7ea
{
Step s(m,0x6ec7ea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ec7eb
{
Step s(m,0x6ec7eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ec7ec
{
Step s(m,0x6ec7ec,2);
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
// guest 0x6ec7ee
{
Step s(m,0x6ec7ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ec7ef
{
Step s(m,0x6ec7ef,4);
[[maybe_unused]] const Word t0=add(0x40u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ec7f3
{
Step s(m,0x6ec7f3,2);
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
// guest 0x6ec7f5
{
Step s(m,0x6ec7f5,5);
return s.call(0x6ec6e0,0x694b8e,0x6ec7fa);
}
L6ec7fa:
// guest 0x6ec7fa
{
Step s(m,0x6ec7fa,3);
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
// guest 0x6ec7fd
{
Step s(m,0x6ec7fd,3);
return s.ret(16);
}
L6ec800:
// guest 0x6ec800
{
Step s(m,0x6ec800,6);
s.put(8,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x6ec806
{
Step s(m,0x6ec806,5);
[[maybe_unused]] const Word t0=0x8d4b60u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec80b
{
Step s(m,0x6ec80b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L6ec80c:
// guest 0x6ec80c
{
Step s(m,0x6ec80c,5);
return s.call(0x6ec6e0,0x6e0f80,0x6ec811);
}
L6ec811:
// guest 0x6ec811
{
Step s(m,0x6ec811,4);
[[maybe_unused]] const Word t0=add(0x54u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ec815
{
Step s(m,0x6ec815,3);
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
// guest 0x6ec818
{
Step s(m,0x6ec818,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ec819
{
Step s(m,0x6ec819,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ec81a
{
Step s(m,0x6ec81a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ec81b
{
Step s(m,0x6ec81b,2);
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
// guest 0x6ec81d
{
Step s(m,0x6ec81d,3);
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
// guest 0x6ec820
{
Step s(m,0x6ec820,5);
return s.call(0x6ec6e0,0x694b8e,0x6ec825);
}
L6ec825:
// guest 0x6ec825
{
Step s(m,0x6ec825,3);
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
// guest 0x6ec828
{
Step s(m,0x6ec828,3);
return s.ret(16);
}
}
Transfer fn_6ec830(Machine& m,u32 pc){
switch(pc){
case 0x6ec830:goto L6ec830;
case 0x6ec845:goto L6ec845;
case 0x6ec858:goto L6ec858;
case 0x6ec86f:goto L6ec86f;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ec830:
// guest 0x6ec830
{
Step s(m,0x6ec830,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ec833
{
Step s(m,0x6ec833,5);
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
// guest 0x6ec838
{
Step s(m,0x6ec838,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ec863;
}
// guest 0x6ec83a
{
Step s(m,0x6ec83a,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec83f
{
Step s(m,0x6ec83f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec840
{
Step s(m,0x6ec840,5);
return s.call(0x6ec830,0x6d5670,0x6ec845);
}
L6ec845:
// guest 0x6ec845
{
Step s(m,0x6ec845,3);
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
// guest 0x6ec848
{
Step s(m,0x6ec848,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec84a
{
Step s(m,0x6ec84a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec863;
}
// guest 0x6ec84c
{
Step s(m,0x6ec84c,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec84d
{
Step s(m,0x6ec84d,5);
[[maybe_unused]] const Word t0=0x8d4bf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec852
{
Step s(m,0x6ec852,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec853
{
Step s(m,0x6ec853,5);
return s.call(0x6ec830,0x6e7c50,0x6ec858);
}
L6ec858:
// guest 0x6ec858
{
Step s(m,0x6ec858,3);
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
// guest 0x6ec85b
{
Step s(m,0x6ec85b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec85d
{
Step s(m,0x6ec85d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec87a;
}
// guest 0x6ec85f
{
Step s(m,0x6ec85f,3);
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
// guest 0x6ec862
{
Step s(m,0x6ec862,1);
return s.ret(0);
}
L6ec863:
// guest 0x6ec863
{
Step s(m,0x6ec863,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec864
{
Step s(m,0x6ec864,5);
[[maybe_unused]] const Word t0=0x8d4bd4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec869
{
Step s(m,0x6ec869,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ec86a
{
Step s(m,0x6ec86a,5);
return s.call(0x6ec830,0x6e7c50,0x6ec86f);
}
L6ec86f:
// guest 0x6ec86f
{
Step s(m,0x6ec86f,3);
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
// guest 0x6ec872
{
Step s(m,0x6ec872,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ec874
{
Step s(m,0x6ec874,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ec87a;
}
// guest 0x6ec876
{
Step s(m,0x6ec876,3);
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
// guest 0x6ec879
{
Step s(m,0x6ec879,1);
return s.ret(0);
}
L6ec87a:
// guest 0x6ec87a
{
Step s(m,0x6ec87a,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x6ec87e
{
Step s(m,0x6ec87e,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6ec883
{
Step s(m,0x6ec883,1);
return s.ret(0);
}
}
Transfer fn_6ecc00(Machine& m,u32 pc){
switch(pc){
case 0x6ecc00:goto L6ecc00;
case 0x6ecc1b:goto L6ecc1b;
case 0x6ecc32:goto L6ecc32;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ecc00:
// guest 0x6ecc00
{
Step s(m,0x6ecc00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc01
{
Step s(m,0x6ecc01,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc02
{
Step s(m,0x6ecc02,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ecc06
{
Step s(m,0x6ecc06,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ecc09
{
Step s(m,0x6ecc09,5);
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
// guest 0x6ecc0e
{
Step s(m,0x6ecc0e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ecc46;
}
// guest 0x6ecc10
{
Step s(m,0x6ecc10,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc15
{
Step s(m,0x6ecc15,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc16
{
Step s(m,0x6ecc16,5);
return s.call(0x6ecc00,0x6d5670,0x6ecc1b);
}
L6ecc1b:
// guest 0x6ecc1b
{
Step s(m,0x6ecc1b,3);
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
// guest 0x6ecc1e
{
Step s(m,0x6ecc1e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ecc20
{
Step s(m,0x6ecc20,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ecc46;
}
// guest 0x6ecc22
{
Step s(m,0x6ecc22,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ecc26
{
Step s(m,0x6ecc26,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc27
{
Step s(m,0x6ecc27,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ecc2b
{
Step s(m,0x6ecc2b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc2c
{
Step s(m,0x6ecc2c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ecc2d
{
Step s(m,0x6ecc2d,5);
return s.call(0x6ecc00,0x6ea420,0x6ecc32);
}
L6ecc32:
// guest 0x6ecc32
{
Step s(m,0x6ecc32,3);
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
// guest 0x6ecc35
{
Step s(m,0x6ecc35,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ecc37
{
Step s(m,0x6ecc37,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ecc3f;
}
// guest 0x6ecc39
{
Step s(m,0x6ecc39,3);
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
// guest 0x6ecc3c
{
Step s(m,0x6ecc3c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ecc3d
{
Step s(m,0x6ecc3d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ecc3e
{
Step s(m,0x6ecc3e,1);
return s.ret(0);
}
L6ecc3f:
// guest 0x6ecc3f
{
Step s(m,0x6ecc3f,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ecc43
{
Step s(m,0x6ecc43,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ecc44
{
Step s(m,0x6ecc44,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ecc45
{
Step s(m,0x6ecc45,1);
return s.ret(0);
}
L6ecc46:
// guest 0x6ecc46
{
Step s(m,0x6ecc46,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ecc49
{
Step s(m,0x6ecc49,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ecc4a
{
Step s(m,0x6ecc4a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6ecc4b
{
Step s(m,0x6ecc4b,1);
return s.ret(0);
}
}
Transfer fn_6ef270(Machine& m,u32 pc){
switch(pc){
case 0x6ef270:goto L6ef270;
case 0x6ef28a:goto L6ef28a;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ef270:
// guest 0x6ef270
{
Step s(m,0x6ef270,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1b450u,32));
s.set_flag(516,((t2^0xa1b450u^(t2-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1b450u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1b450u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ef277
{
Step s(m,0x6ef277,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef27d;
}
// guest 0x6ef279
{
Step s(m,0x6ef279,3);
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
// guest 0x6ef27c
{
Step s(m,0x6ef27c,1);
return s.ret(0);
}
L6ef27d:
// guest 0x6ef27d
{
Step s(m,0x6ef27d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ef280
{
Step s(m,0x6ef280,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef281
{
Step s(m,0x6ef281,3);
s.set_flag(512,carry(s.reg(0,4),0x14u,32));
s.set_flag(516,((s.reg(0,4)^0x14u^(s.reg(0,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x14u,32));
s.put(0,4,add(s.reg(0,4),0x14u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ef284
{
Step s(m,0x6ef284,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef285
{
Step s(m,0x6ef285,5);
return s.call(0x6ef270,0x6ec9b0,0x6ef28a);
}
L6ef28a:
// guest 0x6ef28a
{
Step s(m,0x6ef28a,3);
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
// guest 0x6ef28d
{
Step s(m,0x6ef28d,1);
return s.ret(0);
}
}
Transfer fn_6ef630(Machine& m,u32 pc){
switch(pc){
case 0x6ef630:goto L6ef630;
case 0x6ef65b:goto L6ef65b;
case 0x6ef684:goto L6ef684;
case 0x6ef6ae:goto L6ef6ae;
case 0x6ef6ba:goto L6ef6ba;
case 0x6ef6f1:goto L6ef6f1;
case 0x6ef745:goto L6ef745;
case 0x6ef761:goto L6ef761;
case 0x6ef7a1:goto L6ef7a1;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ef630:
// guest 0x6ef630
{
Step s(m,0x6ef630,3);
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
// guest 0x6ef633
{
Step s(m,0x6ef633,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ef637
{
Step s(m,0x6ef637,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef638
{
Step s(m,0x6ef638,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef63c
{
Step s(m,0x6ef63c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef63d
{
Step s(m,0x6ef63d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef63e
{
Step s(m,0x6ef63e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef63f
{
Step s(m,0x6ef63f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef640
{
Step s(m,0x6ef640,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef642
{
Step s(m,0x6ef642,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef644
{
Step s(m,0x6ef644,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef647
{
Step s(m,0x6ef647,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef649
{
Step s(m,0x6ef649,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ef64c
{
Step s(m,0x6ef64c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef64d
{
Step s(m,0x6ef64d,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef651
{
Step s(m,0x6ef651,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef652
{
Step s(m,0x6ef652,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6ef654
{
Step s(m,0x6ef654,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x6ef656
{
Step s(m,0x6ef656,5);
return s.call(0x6ef630,0x6eb7e0,0x6ef65b);
}
L6ef65b:
// guest 0x6ef65b
{
Step s(m,0x6ef65b,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef65d
{
Step s(m,0x6ef65d,2);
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
// guest 0x6ef65f
{
Step s(m,0x6ef65f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef691;
}
// guest 0x6ef661
{
Step s(m,0x6ef661,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1b450u,32));
s.set_flag(516,((t2^0xa1b450u^(t2-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1b450u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1b450u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ef668
{
Step s(m,0x6ef668,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef679;
}
// guest 0x6ef66a
{
Step s(m,0x6ef66a,3);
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
// guest 0x6ef66d
{
Step s(m,0x6ef66d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef66e
{
Step s(m,0x6ef66e,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6ef670
{
Step s(m,0x6ef670,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef671
{
Step s(m,0x6ef671,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef672
{
Step s(m,0x6ef672,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef673
{
Step s(m,0x6ef673,3);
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
// guest 0x6ef676
{
Step s(m,0x6ef676,3);
return s.ret(8);
}
L6ef679:
// guest 0x6ef679
{
Step s(m,0x6ef679,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef67d
{
Step s(m,0x6ef67d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef67e
{
Step s(m,0x6ef67e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef67f
{
Step s(m,0x6ef67f,5);
return s.call(0x6ef630,0x6ec9b0,0x6ef684);
}
L6ef684:
// guest 0x6ef684
{
Step s(m,0x6ef684,3);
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
// guest 0x6ef687
{
Step s(m,0x6ef687,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef688
{
Step s(m,0x6ef688,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef689
{
Step s(m,0x6ef689,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef68a
{
Step s(m,0x6ef68a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef68b
{
Step s(m,0x6ef68b,3);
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
// guest 0x6ef68e
{
Step s(m,0x6ef68e,3);
return s.ret(8);
}
L6ef691:
// guest 0x6ef691
{
Step s(m,0x6ef691,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x6ef693
{
Step s(m,0x6ef693,3);
[[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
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
// guest 0x6ef696
{
Step s(m,0x6ef696,2);
s.put(12,4,s.reg(28,4));
s.retire();
}
// guest 0x6ef698
{
Step s(m,0x6ef698,2);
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
// guest 0x6ef69a
{
Step s(m,0x6ef69a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef6a5;
}
// guest 0x6ef69c
{
Step s(m,0x6ef69c,5);
s.put(0,4,s.load(0xa6c63cu,4));
s.retire();
}
// guest 0x6ef6a1
{
Step s(m,0x6ef6a1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ef6a3
{
Step s(m,0x6ef6a3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef6fd;
}
L6ef6a5:
// guest 0x6ef6a5
{
Step s(m,0x6ef6a5,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x18u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ef6a8
{
Step s(m,0x6ef6a8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef6a9
{
Step s(m,0x6ef6a9,5);
return s.call(0x6ef630,0x723860,0x6ef6ae);
}
L6ef6ae:
// guest 0x6ef6ae
{
Step s(m,0x6ef6ae,3);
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
// guest 0x6ef6b1
{
Step s(m,0x6ef6b1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ef6b3
{
Step s(m,0x6ef6b3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef6bc;
}
// guest 0x6ef6b5
{
Step s(m,0x6ef6b5,5);
return s.call(0x6ef630,0x6e1210,0x6ef6ba);
}
L6ef6ba:
// guest 0x6ef6ba
{
Step s(m,0x6ef6ba,2);
s.retire();
goto L6ef700;
}
L6ef6bc:
// guest 0x6ef6bc
{
Step s(m,0x6ef6bc,2);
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
// guest 0x6ef6be
{
Step s(m,0x6ef6be,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef6c1
{
Step s(m,0x6ef6c1,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0xa1b450u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef6c8
{
Step s(m,0x6ef6c8,6);
[[maybe_unused]] const Word t0=0x1u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x6ef6ce
{
Step s(m,0x6ef6ce,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef6d5
{
Step s(m,0x6ef6d5,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef6dc
{
Step s(m,0x6ef6dc,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x0u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x6ef6e1
{
Step s(m,0x6ef6e1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef700;
}
// guest 0x6ef6e3
{
Step s(m,0x6ef6e3,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef6e7
{
Step s(m,0x6ef6e7,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6ef6eb
{
Step s(m,0x6ef6eb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef6ec
{
Step s(m,0x6ef6ec,5);
return s.call(0x6ef630,0x6ec890,0x6ef6f1);
}
L6ef6f1:
// guest 0x6ef6f1
{
Step s(m,0x6ef6f1,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef6f5
{
Step s(m,0x6ef6f5,3);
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
// guest 0x6ef6f8
{
Step s(m,0x6ef6f8,5);
s.store(0xa6c63cu,4,s.reg(0,4));
s.retire();
}
L6ef6fd:
// guest 0x6ef6fd
{
Step s(m,0x6ef6fd,3);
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
L6ef700:
// guest 0x6ef700
{
Step s(m,0x6ef700,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef702
{
Step s(m,0x6ef702,2);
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
// guest 0x6ef704
{
Step s(m,0x6ef704,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef708
{
Step s(m,0x6ef708,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef714;
}
// guest 0x6ef70a
{
Step s(m,0x6ef70a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef70b
{
Step s(m,0x6ef70b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef70c
{
Step s(m,0x6ef70c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef70d
{
Step s(m,0x6ef70d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef70e
{
Step s(m,0x6ef70e,3);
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
// guest 0x6ef711
{
Step s(m,0x6ef711,3);
return s.ret(8);
}
L6ef714:
// guest 0x6ef714
{
Step s(m,0x6ef714,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef718
{
Step s(m,0x6ef718,2);
s.set_flag(512,carry(s.reg(28,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(24,4)^(s.reg(28,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),s.reg(24,4),32));
s.put(28,4,add(s.reg(28,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ef71a
{
Step s(m,0x6ef71a,3);
s.set_flag(512,carry(s.reg(12,4),0x14u,32));
s.set_flag(516,((s.reg(12,4)^0x14u^(s.reg(12,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),0x14u,32));
s.put(12,4,add(s.reg(12,4),0x14u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ef71d
{
Step s(m,0x6ef71d,2);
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
// guest 0x6ef71f
{
Step s(m,0x6ef71f,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef723
{
Step s(m,0x6ef723,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6ef792;
}
L6ef725:
// guest 0x6ef725
{
Step s(m,0x6ef725,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ef729
{
Step s(m,0x6ef729,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6ef72d
{
Step s(m,0x6ef72d,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef72f
{
Step s(m,0x6ef72f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef730
{
Step s(m,0x6ef730,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6ef732
{
Step s(m,0x6ef732,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef733
{
Step s(m,0x6ef733,2);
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
// guest 0x6ef735
{
Step s(m,0x6ef735,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef736
{
Step s(m,0x6ef736,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x6ef73b
{
Step s(m,0x6ef73b,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef73d
{
Step s(m,0x6ef73d,3);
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
// guest 0x6ef740
{
Step s(m,0x6ef740,5);
return s.call(0x6ef630,0x6eb5b0,0x6ef745);
}
L6ef745:
// guest 0x6ef745
{
Step s(m,0x6ef745,3);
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
// guest 0x6ef748
{
Step s(m,0x6ef748,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6ef792;
}
// guest 0x6ef74a
{
Step s(m,0x6ef74a,2);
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
// guest 0x6ef74c
{
Step s(m,0x6ef74c,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef74e
{
Step s(m,0x6ef74e,2);
s.set_flag(512,less(s.reg(28,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(24,4)^(s.reg(28,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(24,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ef750
{
Step s(m,0x6ef750,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6ef753
{
Step s(m,0x6ef753,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef757
{
Step s(m,0x6ef757,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6ef766;
}
// guest 0x6ef759
{
Step s(m,0x6ef759,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef75a
{
Step s(m,0x6ef75a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef75b
{
Step s(m,0x6ef75b,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef75c
{
Step s(m,0x6ef75c,5);
return s.call(0x6ef630,0x695030,0x6ef761);
}
L6ef761:
// guest 0x6ef761
{
Step s(m,0x6ef761,3);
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
// guest 0x6ef764
{
Step s(m,0x6ef764,2);
s.retire();
goto L6ef77d;
}
L6ef766:
// guest 0x6ef766
{
Step s(m,0x6ef766,2);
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
// guest 0x6ef768
{
Step s(m,0x6ef768,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef77d;
}
// guest 0x6ef76a
{
Step s(m,0x6ef76a,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x6ef76c
{
Step s(m,0x6ef76c,2);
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
// guest 0x6ef76e
{
Step s(m,0x6ef76e,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
L6ef770:
// guest 0x6ef770
{
Step s(m,0x6ef770,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,1,t2);
s.retire();
}
// guest 0x6ef773
{
Step s(m,0x6ef773,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x6ef775
{
Step s(m,0x6ef775,3);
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
// guest 0x6ef778
{
Step s(m,0x6ef778,3);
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
// guest 0x6ef77b
{
Step s(m,0x6ef77b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef770;
}
L6ef77d:
// guest 0x6ef77d
{
Step s(m,0x6ef77d,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef781
{
Step s(m,0x6ef781,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6ef785
{
Step s(m,0x6ef785,2);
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
// guest 0x6ef787
{
Step s(m,0x6ef787,2);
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
// guest 0x6ef789
{
Step s(m,0x6ef789,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef78d
{
Step s(m,0x6ef78d,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef790
{
Step s(m,0x6ef790,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6ef725;
}
L6ef792:
// guest 0x6ef792
{
Step s(m,0x6ef792,2);
s.set_flag(512,less(s.reg(28,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(24,4)^(s.reg(28,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(24,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6ef794
{
Step s(m,0x6ef794,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6ef797
{
Step s(m,0x6ef797,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6ef7b2;
}
// guest 0x6ef799
{
Step s(m,0x6ef799,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef79a
{
Step s(m,0x6ef79a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef79b
{
Step s(m,0x6ef79b,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef79c
{
Step s(m,0x6ef79c,5);
return s.call(0x6ef630,0x695030,0x6ef7a1);
}
L6ef7a1:
// guest 0x6ef7a1
{
Step s(m,0x6ef7a1,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef7a5
{
Step s(m,0x6ef7a5,3);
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
// guest 0x6ef7a8
{
Step s(m,0x6ef7a8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef7a9
{
Step s(m,0x6ef7a9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef7aa
{
Step s(m,0x6ef7aa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef7ab
{
Step s(m,0x6ef7ab,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef7ac
{
Step s(m,0x6ef7ac,3);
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
// guest 0x6ef7af
{
Step s(m,0x6ef7af,3);
return s.ret(8);
}
L6ef7b2:
// guest 0x6ef7b2
{
Step s(m,0x6ef7b2,2);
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
// guest 0x6ef7b4
{
Step s(m,0x6ef7b4,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef7c5;
}
// guest 0x6ef7b6
{
Step s(m,0x6ef7b6,2);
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
L6ef7b8:
// guest 0x6ef7b8
{
Step s(m,0x6ef7b8,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,1,t2);
s.retire();
}
// guest 0x6ef7bb
{
Step s(m,0x6ef7bb,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(12,4),1,t0);
s.retire();
}
// guest 0x6ef7bd
{
Step s(m,0x6ef7bd,3);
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
// guest 0x6ef7c0
{
Step s(m,0x6ef7c0,3);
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
// guest 0x6ef7c3
{
Step s(m,0x6ef7c3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef7b8;
}
L6ef7c5:
// guest 0x6ef7c5
{
Step s(m,0x6ef7c5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef7c9
{
Step s(m,0x6ef7c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6ef7ca
{
Step s(m,0x6ef7ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef7cb
{
Step s(m,0x6ef7cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef7cc
{
Step s(m,0x6ef7cc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef7cd
{
Step s(m,0x6ef7cd,3);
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
// guest 0x6ef7d0
{
Step s(m,0x6ef7d0,3);
return s.ret(8);
}
}
Transfer fn_6ef940(Machine& m,u32 pc){
switch(pc){
case 0x6ef940:goto L6ef940;
case 0x6ef965:goto L6ef965;
case 0x6ef98c:goto L6ef98c;
case 0x6ef9ae:goto L6ef9ae;
case 0x6ef9ba:goto L6ef9ba;
case 0x6ef9f1:goto L6ef9f1;
case 0x6efa21:goto L6efa21;
case 0x6efa5b:goto L6efa5b;
case 0x6efabb:goto L6efabb;
case 0x6efad3:goto L6efad3;
default: throw Fault{Stop::unknown_pc,pc};
}
L6ef940:
// guest 0x6ef940
{
Step s(m,0x6ef940,3);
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
// guest 0x6ef943
{
Step s(m,0x6ef943,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef944
{
Step s(m,0x6ef944,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef945
{
Step s(m,0x6ef945,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef946
{
Step s(m,0x6ef946,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6ef948
{
Step s(m,0x6ef948,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef94c
{
Step s(m,0x6ef94c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef94f
{
Step s(m,0x6ef94f,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef951
{
Step s(m,0x6ef951,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef952
{
Step s(m,0x6ef952,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef953
{
Step s(m,0x6ef953,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.put(12,4,t0);
s.retire();
}
// guest 0x6ef956
{
Step s(m,0x6ef956,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef957
{
Step s(m,0x6ef957,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x6ef95c
{
Step s(m,0x6ef95c,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x6ef95e
{
Step s(m,0x6ef95e,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x6ef960
{
Step s(m,0x6ef960,5);
return s.call(0x6ef940,0x6eb5b0,0x6ef965);
}
L6ef965:
// guest 0x6ef965
{
Step s(m,0x6ef965,3);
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
// guest 0x6ef968
{
Step s(m,0x6ef968,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef96c
{
Step s(m,0x6ef96c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef998;
}
// guest 0x6ef96e
{
Step s(m,0x6ef96e,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1b450u,32));
s.set_flag(516,((t2^0xa1b450u^(t2-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1b450u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1b450u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6ef975
{
Step s(m,0x6ef975,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef985;
}
// guest 0x6ef977
{
Step s(m,0x6ef977,3);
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
// guest 0x6ef97a
{
Step s(m,0x6ef97a,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6ef97c
{
Step s(m,0x6ef97c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef97d
{
Step s(m,0x6ef97d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef97e
{
Step s(m,0x6ef97e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef97f
{
Step s(m,0x6ef97f,3);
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
// guest 0x6ef982
{
Step s(m,0x6ef982,3);
return s.ret(12);
}
L6ef985:
// guest 0x6ef985
{
Step s(m,0x6ef985,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef986
{
Step s(m,0x6ef986,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef987
{
Step s(m,0x6ef987,5);
return s.call(0x6ef940,0x6ec9b0,0x6ef98c);
}
L6ef98c:
// guest 0x6ef98c
{
Step s(m,0x6ef98c,3);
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
// guest 0x6ef98f
{
Step s(m,0x6ef98f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6ef990
{
Step s(m,0x6ef990,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6ef991
{
Step s(m,0x6ef991,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6ef992
{
Step s(m,0x6ef992,3);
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
// guest 0x6ef995
{
Step s(m,0x6ef995,3);
return s.ret(12);
}
L6ef998:
// guest 0x6ef998
{
Step s(m,0x6ef998,2);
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
// guest 0x6ef99a
{
Step s(m,0x6ef99a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef9a5;
}
// guest 0x6ef99c
{
Step s(m,0x6ef99c,5);
s.put(0,4,s.load(0xa6c63cu,4));
s.retire();
}
// guest 0x6ef9a1
{
Step s(m,0x6ef9a1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ef9a3
{
Step s(m,0x6ef9a3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef9fd;
}
L6ef9a5:
// guest 0x6ef9a5
{
Step s(m,0x6ef9a5,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x18u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6ef9a8
{
Step s(m,0x6ef9a8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef9a9
{
Step s(m,0x6ef9a9,5);
return s.call(0x6ef940,0x723860,0x6ef9ae);
}
L6ef9ae:
// guest 0x6ef9ae
{
Step s(m,0x6ef9ae,3);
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
// guest 0x6ef9b1
{
Step s(m,0x6ef9b1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6ef9b3
{
Step s(m,0x6ef9b3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6ef9bc;
}
// guest 0x6ef9b5
{
Step s(m,0x6ef9b5,5);
return s.call(0x6ef940,0x6e1210,0x6ef9ba);
}
L6ef9ba:
// guest 0x6ef9ba
{
Step s(m,0x6ef9ba,2);
s.retire();
goto L6efa00;
}
L6ef9bc:
// guest 0x6ef9bc
{
Step s(m,0x6ef9bc,2);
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
// guest 0x6ef9be
{
Step s(m,0x6ef9be,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef9c1
{
Step s(m,0x6ef9c1,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0xa1b450u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef9c8
{
Step s(m,0x6ef9c8,6);
[[maybe_unused]] const Word t0=0x1u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x6ef9ce
{
Step s(m,0x6ef9ce,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef9d5
{
Step s(m,0x6ef9d5,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef9dc
{
Step s(m,0x6ef9dc,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x0u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x6ef9e1
{
Step s(m,0x6ef9e1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa00;
}
// guest 0x6ef9e3
{
Step s(m,0x6ef9e3,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6ef9e7
{
Step s(m,0x6ef9e7,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6ef9e8
{
Step s(m,0x6ef9e8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6ef9ec
{
Step s(m,0x6ef9ec,5);
return s.call(0x6ef940,0x6ec890,0x6ef9f1);
}
L6ef9f1:
// guest 0x6ef9f1
{
Step s(m,0x6ef9f1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6ef9f5
{
Step s(m,0x6ef9f5,3);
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
// guest 0x6ef9f8
{
Step s(m,0x6ef9f8,5);
s.store(0xa6c63cu,4,s.reg(0,4));
s.retire();
}
L6ef9fd:
// guest 0x6ef9fd
{
Step s(m,0x6ef9fd,3);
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
L6efa00:
// guest 0x6efa00
{
Step s(m,0x6efa00,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6efa02
{
Step s(m,0x6efa02,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6efa06
{
Step s(m,0x6efa06,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa11;
}
// guest 0x6efa08
{
Step s(m,0x6efa08,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6efa09
{
Step s(m,0x6efa09,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6efa0a
{
Step s(m,0x6efa0a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6efa0b
{
Step s(m,0x6efa0b,3);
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
// guest 0x6efa0e
{
Step s(m,0x6efa0e,3);
return s.ret(12);
}
L6efa11:
// guest 0x6efa11
{
Step s(m,0x6efa11,3);
s.set_flag(512,carry(s.reg(0,4),0x14u,32));
s.set_flag(516,((s.reg(0,4)^0x14u^(s.reg(0,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x14u,32));
s.put(0,4,add(s.reg(0,4),0x14u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa14
{
Step s(m,0x6efa14,3);
[[maybe_unused]] const Word t0=s.reg(20,4);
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
// guest 0x6efa17
{
Step s(m,0x6efa17,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6efa26;
}
// guest 0x6efa19
{
Step s(m,0x6efa19,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa1a
{
Step s(m,0x6efa1a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa1b
{
Step s(m,0x6efa1b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa1c
{
Step s(m,0x6efa1c,5);
return s.call(0x6ef940,0x695030,0x6efa21);
}
L6efa21:
// guest 0x6efa21
{
Step s(m,0x6efa21,3);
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
// guest 0x6efa24
{
Step s(m,0x6efa24,2);
s.retire();
goto L6efa3d;
}
L6efa26:
// guest 0x6efa26
{
Step s(m,0x6efa26,2);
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
// guest 0x6efa28
{
Step s(m,0x6efa28,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa3d;
}
// guest 0x6efa2a
{
Step s(m,0x6efa2a,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x6efa2c
{
Step s(m,0x6efa2c,2);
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
// guest 0x6efa2e
{
Step s(m,0x6efa2e,2);
s.put(24,4,s.reg(20,4));
s.retire();
}
L6efa30:
// guest 0x6efa30
{
Step s(m,0x6efa30,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,1,t2);
s.retire();
}
// guest 0x6efa33
{
Step s(m,0x6efa33,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x6efa35
{
Step s(m,0x6efa35,3);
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
// guest 0x6efa38
{
Step s(m,0x6efa38,3);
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
// guest 0x6efa3b
{
Step s(m,0x6efa3b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa30;
}
L6efa3d:
// guest 0x6efa3d
{
Step s(m,0x6efa3d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6efa41
{
Step s(m,0x6efa41,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6efa45
{
Step s(m,0x6efa45,3);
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
// guest 0x6efa48
{
Step s(m,0x6efa48,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa4a
{
Step s(m,0x6efa4a,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6efa4d
{
Step s(m,0x6efa4d,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6efa60;
}
// guest 0x6efa4f
{
Step s(m,0x6efa4f,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6efa53
{
Step s(m,0x6efa53,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa54
{
Step s(m,0x6efa54,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa55
{
Step s(m,0x6efa55,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efa56
{
Step s(m,0x6efa56,5);
return s.call(0x6ef940,0x695030,0x6efa5b);
}
L6efa5b:
// guest 0x6efa5b
{
Step s(m,0x6efa5b,3);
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
// guest 0x6efa5e
{
Step s(m,0x6efa5e,2);
s.retire();
goto L6efa7d;
}
L6efa60:
// guest 0x6efa60
{
Step s(m,0x6efa60,2);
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
// guest 0x6efa62
{
Step s(m,0x6efa62,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa7d;
}
// guest 0x6efa64
{
Step s(m,0x6efa64,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6efa68
{
Step s(m,0x6efa68,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6efa6a
{
Step s(m,0x6efa6a,2);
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
// guest 0x6efa6c
{
Step s(m,0x6efa6c,2);
s.put(8,4,s.reg(28,4));
s.retire();
}
// guest 0x6efa6e
{
Step s(m,0x6efa6e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L6efa70:
// guest 0x6efa70
{
Step s(m,0x6efa70,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,1,t2);
s.retire();
}
// guest 0x6efa73
{
Step s(m,0x6efa73,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x6efa75
{
Step s(m,0x6efa75,3);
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
// guest 0x6efa78
{
Step s(m,0x6efa78,3);
s.set_flag(512,less(s.reg(8,4),0x1u,32));
s.set_flag(516,((s.reg(8,4)^0x1u^(s.reg(8,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x1u,32));
s.put(8,4,sub(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa7b
{
Step s(m,0x6efa7b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efa70;
}
L6efa7d:
// guest 0x6efa7d
{
Step s(m,0x6efa7d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6efa81
{
Step s(m,0x6efa81,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6efa85
{
Step s(m,0x6efa85,3);
s.set_flag(512,carry(s.reg(0,4),0x14u,32));
s.set_flag(516,((s.reg(0,4)^0x14u^(s.reg(0,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x14u,32));
s.put(0,4,add(s.reg(0,4),0x14u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa88
{
Step s(m,0x6efa88,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(20,4)^(s.reg(0,4)+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(20,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa8a
{
Step s(m,0x6efa8a,3);
s.set_flag(512,less(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),0x1u,32));
s.put(12,4,sub(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa8d
{
Step s(m,0x6efa8d,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(28,4)^(s.reg(24,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(28,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efa8f
{
Step s(m,0x6efa8f,2);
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
// guest 0x6efa91
{
Step s(m,0x6efa91,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6efa95
{
Step s(m,0x6efa95,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6efafc;
}
// guest 0x6efa97
{
Step s(m,0x6efa97,2);
s.retire();
goto L6efaa0;
}
L6efaa0:
// guest 0x6efaa0
{
Step s(m,0x6efaa0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6efaa4
{
Step s(m,0x6efaa4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6efaa8
{
Step s(m,0x6efaa8,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efaaa
{
Step s(m,0x6efaaa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efaab
{
Step s(m,0x6efaab,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efaac
{
Step s(m,0x6efaac,2);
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
// guest 0x6efaae
{
Step s(m,0x6efaae,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efaaf
{
Step s(m,0x6efaaf,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x6efab4
{
Step s(m,0x6efab4,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x6efab6
{
Step s(m,0x6efab6,5);
return s.call(0x6ef940,0x6eb5b0,0x6efabb);
}
L6efabb:
// guest 0x6efabb
{
Step s(m,0x6efabb,3);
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
// guest 0x6efabe
{
Step s(m,0x6efabe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6efafc;
}
// guest 0x6efac0
{
Step s(m,0x6efac0,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efac2
{
Step s(m,0x6efac2,3);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6efac5
{
Step s(m,0x6efac5,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6efad8;
}
// guest 0x6efac7
{
Step s(m,0x6efac7,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6efacb
{
Step s(m,0x6efacb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efacc
{
Step s(m,0x6efacc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6efacd
{
Step s(m,0x6efacd,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6eface
{
Step s(m,0x6eface,5);
return s.call(0x6ef940,0x695030,0x6efad3);
}
L6efad3:
// guest 0x6efad3
{
Step s(m,0x6efad3,3);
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
// guest 0x6efad6
{
Step s(m,0x6efad6,2);
s.retire();
goto L6efaf3;
}
L6efad8:
// guest 0x6efad8
{
Step s(m,0x6efad8,2);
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
// guest 0x6efada
{
Step s(m,0x6efada,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efaf3;
}
// guest 0x6efadc
{
Step s(m,0x6efadc,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6efae0
{
Step s(m,0x6efae0,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6efae2
{
Step s(m,0x6efae2,2);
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
// guest 0x6efae4
{
Step s(m,0x6efae4,2);
s.put(20,4,s.reg(28,4));
s.retire();
}
L6efae6:
// guest 0x6efae6
{
Step s(m,0x6efae6,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(8,1,t2);
s.retire();
}
// guest 0x6efae9
{
Step s(m,0x6efae9,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x6efaeb
{
Step s(m,0x6efaeb,3);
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
// guest 0x6efaee
{
Step s(m,0x6efaee,3);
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
// guest 0x6efaf1
{
Step s(m,0x6efaf1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6efae6;
}
L6efaf3:
// guest 0x6efaf3
{
Step s(m,0x6efaf3,3);
s.set_flag(512,less(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),0x1u,32));
s.put(12,4,sub(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efaf6
{
Step s(m,0x6efaf6,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(28,4)^(s.reg(24,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(28,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6efaf8
{
Step s(m,0x6efaf8,2);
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
// guest 0x6efafa
{
Step s(m,0x6efafa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L6efaa0;
}
L6efafc:
// guest 0x6efafc
{
Step s(m,0x6efafc,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6efb00
{
Step s(m,0x6efb00,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6efb01
{
Step s(m,0x6efb01,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6efb02
{
Step s(m,0x6efb02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6efb03
{
Step s(m,0x6efb03,3);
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
// guest 0x6efb06
{
Step s(m,0x6efb06,3);
return s.ret(12);
}
}
}
