#include "machine.hpp"
namespace pcode::integer {
Transfer fn_89ce00(Machine& m,u32 pc){
switch(pc){
case 0x89ce00:goto L89ce00;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ce00:
// guest 0x89ce00
{
Step s(m,0x89ce00,10);
s.store(0xa0d160u,4,0x8a8694u);
s.retire();
}
// guest 0x89ce0a
{
Step s(m,0x89ce0a,1);
return s.ret(0);
}
}
Transfer fn_89ce20(Machine& m,u32 pc){
switch(pc){
case 0x89ce20:goto L89ce20;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ce20:
// guest 0x89ce20
{
Step s(m,0x89ce20,10);
s.store(0xa0d17cu,4,0x8a86d4u);
s.retire();
}
// guest 0x89ce2a
{
Step s(m,0x89ce2a,1);
return s.ret(0);
}
}
Transfer fn_89ce60(Machine& m,u32 pc){
switch(pc){
case 0x89ce60:goto L89ce60;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ce60:
// guest 0x89ce60
{
Step s(m,0x89ce60,10);
s.store(0xa0d184u,4,0x8a8700u);
s.retire();
}
// guest 0x89ce6a
{
Step s(m,0x89ce6a,1);
return s.ret(0);
}
}
Transfer fn_89ced0(Machine& m,u32 pc){
switch(pc){
case 0x89ced0:goto L89ced0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ced0:
// guest 0x89ced0
{
Step s(m,0x89ced0,10);
s.store(0xa0d18cu,4,0x8a8754u);
s.retire();
}
// guest 0x89ceda
{
Step s(m,0x89ceda,1);
return s.ret(0);
}
}
Transfer fn_89cf40(Machine& m,u32 pc){
switch(pc){
case 0x89cf40:goto L89cf40;
default: throw Fault{Stop::unknown_pc,pc};
}
L89cf40:
// guest 0x89cf40
{
Step s(m,0x89cf40,10);
s.store(0xa0d1a4u,4,0x8a87b4u);
s.retire();
}
// guest 0x89cf4a
{
Step s(m,0x89cf4a,1);
return s.ret(0);
}
}
Transfer fn_89d160(Machine& m,u32 pc){
switch(pc){
case 0x89d160:goto L89d160;
case 0x89d183:goto L89d183;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d160:
// guest 0x89d160
{
Step s(m,0x89d160,5);
s.put(0,4,s.load(0xa546e8u,4));
s.retire();
}
// guest 0x89d165
{
Step s(m,0x89d165,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d167
{
Step s(m,0x89d167,10);
s.store(0xa546ccu,4,0x8a93c4u);
s.retire();
}
// guest 0x89d171
{
Step s(m,0x89d171,10);
s.store(0xa546d4u,4,0x8a93b8u);
s.retire();
}
// guest 0x89d17b
{
Step s(m,0x89d17b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d186;
}
// guest 0x89d17d
{
Step s(m,0x89d17d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d17e
{
Step s(m,0x89d17e,5);
return s.call(0x89d160,0x694fc6,0x89d183);
}
L89d183:
// guest 0x89d183
{
Step s(m,0x89d183,3);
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
L89d186:
// guest 0x89d186
{
Step s(m,0x89d186,10);
s.store(0xa546e8u,4,0x0u);
s.retire();
}
// guest 0x89d190
{
Step s(m,0x89d190,10);
s.store(0xa546ecu,4,0x0u);
s.retire();
}
// guest 0x89d19a
{
Step s(m,0x89d19a,10);
s.store(0xa546f0u,4,0x0u);
s.retire();
}
// guest 0x89d1a4
{
Step s(m,0x89d1a4,1);
return s.ret(0);
}
}
Transfer fn_89d290(Machine& m,u32 pc){
switch(pc){
case 0x89d290:goto L89d290;
case 0x89d2b0:goto L89d2b0;
case 0x89d2bb:goto L89d2bb;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d290:
// guest 0x89d290
{
Step s(m,0x89d290,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d291
{
Step s(m,0x89d291,5);
s.put(0,4,s.load(0xa54364u,4));
s.retire();
}
// guest 0x89d296
{
Step s(m,0x89d296,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d298
{
Step s(m,0x89d298,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d2be;
}
// guest 0x89d29a
{
Step s(m,0x89d29a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89d29d
{
Step s(m,0x89d29d,6);
s.put(8,4,s.load(0xa54368u,4));
s.retire();
}
// guest 0x89d2a3
{
Step s(m,0x89d2a3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2a4
{
Step s(m,0x89d2a4,5);
[[maybe_unused]] const Word t0=0xa54360u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2a9
{
Step s(m,0x89d2a9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2aa
{
Step s(m,0x89d2aa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2ab
{
Step s(m,0x89d2ab,5);
return s.call(0x89d290,0x6aa130,0x89d2b0);
}
L89d2b0:
// guest 0x89d2b0
{
Step s(m,0x89d2b0,5);
s.put(0,4,s.load(0xa54364u,4));
s.retire();
}
// guest 0x89d2b5
{
Step s(m,0x89d2b5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2b6
{
Step s(m,0x89d2b6,5);
return s.call(0x89d290,0x694fc6,0x89d2bb);
}
L89d2bb:
// guest 0x89d2bb
{
Step s(m,0x89d2bb,3);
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
L89d2be:
// guest 0x89d2be
{
Step s(m,0x89d2be,10);
s.store(0xa54364u,4,0x0u);
s.retire();
}
// guest 0x89d2c8
{
Step s(m,0x89d2c8,10);
s.store(0xa54368u,4,0x0u);
s.retire();
}
// guest 0x89d2d2
{
Step s(m,0x89d2d2,10);
s.store(0xa5436cu,4,0x0u);
s.retire();
}
// guest 0x89d2dc
{
Step s(m,0x89d2dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x89d2dd
{
Step s(m,0x89d2dd,1);
return s.ret(0);
}
}
Transfer fn_89d2f0(Machine& m,u32 pc){
switch(pc){
case 0x89d2f0:goto L89d2f0;
case 0x89d2ff:goto L89d2ff;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d2f0:
// guest 0x89d2f0
{
Step s(m,0x89d2f0,5);
s.put(0,4,s.load(0xa557e0u,4));
s.retire();
}
// guest 0x89d2f5
{
Step s(m,0x89d2f5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d2f7
{
Step s(m,0x89d2f7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d302;
}
// guest 0x89d2f9
{
Step s(m,0x89d2f9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d2fa
{
Step s(m,0x89d2fa,5);
return s.call(0x89d2f0,0x694fc6,0x89d2ff);
}
L89d2ff:
// guest 0x89d2ff
{
Step s(m,0x89d2ff,3);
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
L89d302:
// guest 0x89d302
{
Step s(m,0x89d302,10);
s.store(0xa557e0u,4,0x0u);
s.retire();
}
// guest 0x89d30c
{
Step s(m,0x89d30c,10);
s.store(0xa557e4u,4,0x0u);
s.retire();
}
// guest 0x89d316
{
Step s(m,0x89d316,10);
s.store(0xa557e8u,4,0x0u);
s.retire();
}
// guest 0x89d320
{
Step s(m,0x89d320,1);
return s.ret(0);
}
}
Transfer fn_89d330(Machine& m,u32 pc){
switch(pc){
case 0x89d330:goto L89d330;
case 0x89d33f:goto L89d33f;
case 0x89d374:goto L89d374;
case 0x89d37b:goto L89d37b;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d330:
// guest 0x89d330
{
Step s(m,0x89d330,5);
s.put(0,4,s.load(0xa55778u,4));
s.retire();
}
// guest 0x89d335
{
Step s(m,0x89d335,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d337
{
Step s(m,0x89d337,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d342;
}
// guest 0x89d339
{
Step s(m,0x89d339,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d33a
{
Step s(m,0x89d33a,5);
return s.call(0x89d330,0x694fc6,0x89d33f);
}
L89d33f:
// guest 0x89d33f
{
Step s(m,0x89d33f,3);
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
L89d342:
// guest 0x89d342
{
Step s(m,0x89d342,5);
[[maybe_unused]] const Word t0=0xa5576cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d347
{
Step s(m,0x89d347,10);
s.store(0xa55778u,4,0x0u);
s.retire();
}
// guest 0x89d351
{
Step s(m,0x89d351,10);
s.store(0xa5577cu,4,0x0u);
s.retire();
}
// guest 0x89d35b
{
Step s(m,0x89d35b,10);
s.store(0xa55780u,4,0x0u);
s.retire();
}
// guest 0x89d365
{
Step s(m,0x89d365,10);
s.store(0xa5576cu,4,0x8a8674u);
s.retire();
}
// guest 0x89d36f
{
Step s(m,0x89d36f,5);
return s.call(0x89d330,0x81ddf0,0x89d374);
}
L89d374:
// guest 0x89d374
{
Step s(m,0x89d374,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x89d376
{
Step s(m,0x89d376,5);
return s.call(0x89d330,0x81dbd0,0x89d37b);
}
L89d37b:
// guest 0x89d37b
{
Step s(m,0x89d37b,1);
return s.ret(0);
}
}
Transfer fn_89d530(Machine& m,u32 pc){
switch(pc){
case 0x89d530:goto L89d530;
case 0x89d544:goto L89d544;
case 0x89d54b:goto L89d54b;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d530:
// guest 0x89d530
{
Step s(m,0x89d530,5);
[[maybe_unused]] const Word t0=0xa0d578u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d535
{
Step s(m,0x89d535,10);
s.store(0xa0d578u,4,0x8a8674u);
s.retire();
}
// guest 0x89d53f
{
Step s(m,0x89d53f,5);
return s.call(0x89d530,0x81ddf0,0x89d544);
}
L89d544:
// guest 0x89d544
{
Step s(m,0x89d544,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x89d546
{
Step s(m,0x89d546,5);
return s.call(0x89d530,0x81dbd0,0x89d54b);
}
L89d54b:
// guest 0x89d54b
{
Step s(m,0x89d54b,1);
return s.ret(0);
}
}
Transfer fn_89d560(Machine& m,u32 pc){
switch(pc){
case 0x89d560:goto L89d560;
case 0x89d579:goto L89d579;
case 0x89d585:goto L89d585;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d560:
// guest 0x89d560
{
Step s(m,0x89d560,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d561
{
Step s(m,0x89d561,5);
s.put(0,4,s.load(0xa55c50u,4));
s.retire();
}
// guest 0x89d566
{
Step s(m,0x89d566,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89d568
{
Step s(m,0x89d568,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d569
{
Step s(m,0x89d569,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d56a
{
Step s(m,0x89d56a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89d56e
{
Step s(m,0x89d56e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d56f
{
Step s(m,0x89d56f,5);
s.put(4,4,0xa55c4cu);
s.retire();
}
// guest 0x89d574
{
Step s(m,0x89d574,5);
return s.call(0x89d560,0x448110,0x89d579);
}
L89d579:
// guest 0x89d579
{
Step s(m,0x89d579,6);
s.put(4,4,s.load(0xa55c50u,4));
s.retire();
}
// guest 0x89d57f
{
Step s(m,0x89d57f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d580
{
Step s(m,0x89d580,5);
return s.call(0x89d560,0x694fc6,0x89d585);
}
L89d585:
// guest 0x89d585
{
Step s(m,0x89d585,2);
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
// guest 0x89d587
{
Step s(m,0x89d587,5);
s.store(0xa55c50u,4,s.reg(0,4));
s.retire();
}
// guest 0x89d58c
{
Step s(m,0x89d58c,5);
s.store(0xa55c54u,4,s.reg(0,4));
s.retire();
}
// guest 0x89d591
{
Step s(m,0x89d591,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89d594
{
Step s(m,0x89d594,1);
return s.ret(0);
}
}
Transfer fn_89d810(Machine& m,u32 pc){
switch(pc){
case 0x89d810:goto L89d810;
case 0x89d81f:goto L89d81f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d810:
// guest 0x89d810
{
Step s(m,0x89d810,5);
s.put(0,4,s.load(0xa56150u,4));
s.retire();
}
// guest 0x89d815
{
Step s(m,0x89d815,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d817
{
Step s(m,0x89d817,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d822;
}
// guest 0x89d819
{
Step s(m,0x89d819,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d81a
{
Step s(m,0x89d81a,5);
return s.call(0x89d810,0x694fc6,0x89d81f);
}
L89d81f:
// guest 0x89d81f
{
Step s(m,0x89d81f,3);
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
L89d822:
// guest 0x89d822
{
Step s(m,0x89d822,10);
s.store(0xa56150u,4,0x0u);
s.retire();
}
// guest 0x89d82c
{
Step s(m,0x89d82c,10);
s.store(0xa56154u,4,0x0u);
s.retire();
}
// guest 0x89d836
{
Step s(m,0x89d836,10);
s.store(0xa56158u,4,0x0u);
s.retire();
}
// guest 0x89d840
{
Step s(m,0x89d840,1);
return s.ret(0);
}
}
Transfer fn_89d850(Machine& m,u32 pc){
switch(pc){
case 0x89d850:goto L89d850;
case 0x89d870:goto L89d870;
case 0x89d87b:goto L89d87b;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d850:
// guest 0x89d850
{
Step s(m,0x89d850,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d851
{
Step s(m,0x89d851,5);
s.put(0,4,s.load(0xa55dbcu,4));
s.retire();
}
// guest 0x89d856
{
Step s(m,0x89d856,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89d858
{
Step s(m,0x89d858,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89d87e;
}
// guest 0x89d85a
{
Step s(m,0x89d85a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89d85d
{
Step s(m,0x89d85d,6);
s.put(8,4,s.load(0xa55dc0u,4));
s.retire();
}
// guest 0x89d863
{
Step s(m,0x89d863,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d864
{
Step s(m,0x89d864,5);
[[maybe_unused]] const Word t0=0xa55db8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d869
{
Step s(m,0x89d869,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d86a
{
Step s(m,0x89d86a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d86b
{
Step s(m,0x89d86b,5);
return s.call(0x89d850,0x44f600,0x89d870);
}
L89d870:
// guest 0x89d870
{
Step s(m,0x89d870,5);
s.put(0,4,s.load(0xa55dbcu,4));
s.retire();
}
// guest 0x89d875
{
Step s(m,0x89d875,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89d876
{
Step s(m,0x89d876,5);
return s.call(0x89d850,0x694fc6,0x89d87b);
}
L89d87b:
// guest 0x89d87b
{
Step s(m,0x89d87b,3);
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
L89d87e:
// guest 0x89d87e
{
Step s(m,0x89d87e,10);
s.store(0xa55dbcu,4,0x0u);
s.retire();
}
// guest 0x89d888
{
Step s(m,0x89d888,10);
s.store(0xa55dc0u,4,0x0u);
s.retire();
}
// guest 0x89d892
{
Step s(m,0x89d892,10);
s.store(0xa55dc4u,4,0x0u);
s.retire();
}
// guest 0x89d89c
{
Step s(m,0x89d89c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x89d89d
{
Step s(m,0x89d89d,1);
return s.ret(0);
}
}
Transfer fn_89d8a0(Machine& m,u32 pc){
switch(pc){
case 0x89d8a0:goto L89d8a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8a0:
// guest 0x89d8a0
{
Step s(m,0x89d8a0,10);
s.store(0xa0d654u,4,0x8ace14u);
s.retire();
}
// guest 0x89d8aa
{
Step s(m,0x89d8aa,1);
return s.ret(0);
}
}
Transfer fn_89d8b0(Machine& m,u32 pc){
switch(pc){
case 0x89d8b0:goto L89d8b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8b0:
// guest 0x89d8b0
{
Step s(m,0x89d8b0,10);
s.store(0xa0d65cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d8ba
{
Step s(m,0x89d8ba,1);
return s.ret(0);
}
}
Transfer fn_89d8c0(Machine& m,u32 pc){
switch(pc){
case 0x89d8c0:goto L89d8c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8c0:
// guest 0x89d8c0
{
Step s(m,0x89d8c0,10);
s.store(0xa0d664u,4,0x8ace14u);
s.retire();
}
// guest 0x89d8ca
{
Step s(m,0x89d8ca,1);
return s.ret(0);
}
}
Transfer fn_89d8d0(Machine& m,u32 pc){
switch(pc){
case 0x89d8d0:goto L89d8d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8d0:
// guest 0x89d8d0
{
Step s(m,0x89d8d0,10);
s.store(0xa0d674u,4,0x8ace14u);
s.retire();
}
// guest 0x89d8da
{
Step s(m,0x89d8da,1);
return s.ret(0);
}
}
Transfer fn_89d8e0(Machine& m,u32 pc){
switch(pc){
case 0x89d8e0:goto L89d8e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8e0:
// guest 0x89d8e0
{
Step s(m,0x89d8e0,10);
s.store(0xa0d67cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d8ea
{
Step s(m,0x89d8ea,1);
return s.ret(0);
}
}
Transfer fn_89d8f0(Machine& m,u32 pc){
switch(pc){
case 0x89d8f0:goto L89d8f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d8f0:
// guest 0x89d8f0
{
Step s(m,0x89d8f0,10);
s.store(0xa0d69cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d8fa
{
Step s(m,0x89d8fa,1);
return s.ret(0);
}
}
Transfer fn_89d900(Machine& m,u32 pc){
switch(pc){
case 0x89d900:goto L89d900;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d900:
// guest 0x89d900
{
Step s(m,0x89d900,10);
s.store(0xa0d7dcu,4,0x8ace14u);
s.retire();
}
// guest 0x89d90a
{
Step s(m,0x89d90a,1);
return s.ret(0);
}
}
Transfer fn_89d910(Machine& m,u32 pc){
switch(pc){
case 0x89d910:goto L89d910;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d910:
// guest 0x89d910
{
Step s(m,0x89d910,10);
s.store(0xa0d7e4u,4,0x8ace14u);
s.retire();
}
// guest 0x89d91a
{
Step s(m,0x89d91a,1);
return s.ret(0);
}
}
Transfer fn_89d920(Machine& m,u32 pc){
switch(pc){
case 0x89d920:goto L89d920;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d920:
// guest 0x89d920
{
Step s(m,0x89d920,10);
s.store(0xa0d7ecu,4,0x8ace14u);
s.retire();
}
// guest 0x89d92a
{
Step s(m,0x89d92a,1);
return s.ret(0);
}
}
Transfer fn_89d930(Machine& m,u32 pc){
switch(pc){
case 0x89d930:goto L89d930;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d930:
// guest 0x89d930
{
Step s(m,0x89d930,10);
s.store(0xa0d804u,4,0x8ace14u);
s.retire();
}
// guest 0x89d93a
{
Step s(m,0x89d93a,1);
return s.ret(0);
}
}
Transfer fn_89d940(Machine& m,u32 pc){
switch(pc){
case 0x89d940:goto L89d940;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d940:
// guest 0x89d940
{
Step s(m,0x89d940,10);
s.store(0xa0d5ecu,4,0x8ace14u);
s.retire();
}
// guest 0x89d94a
{
Step s(m,0x89d94a,1);
return s.ret(0);
}
}
Transfer fn_89d960(Machine& m,u32 pc){
switch(pc){
case 0x89d960:goto L89d960;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d960:
// guest 0x89d960
{
Step s(m,0x89d960,10);
s.store(0xa0d62cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d96a
{
Step s(m,0x89d96a,1);
return s.ret(0);
}
}
Transfer fn_89d970(Machine& m,u32 pc){
switch(pc){
case 0x89d970:goto L89d970;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d970:
// guest 0x89d970
{
Step s(m,0x89d970,10);
s.store(0xa0d634u,4,0x8ace14u);
s.retire();
}
// guest 0x89d97a
{
Step s(m,0x89d97a,1);
return s.ret(0);
}
}
Transfer fn_89d980(Machine& m,u32 pc){
switch(pc){
case 0x89d980:goto L89d980;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d980:
// guest 0x89d980
{
Step s(m,0x89d980,10);
s.store(0xa0d63cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d98a
{
Step s(m,0x89d98a,1);
return s.ret(0);
}
}
Transfer fn_89d990(Machine& m,u32 pc){
switch(pc){
case 0x89d990:goto L89d990;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d990:
// guest 0x89d990
{
Step s(m,0x89d990,10);
s.store(0xa0d644u,4,0x8ace14u);
s.retire();
}
// guest 0x89d99a
{
Step s(m,0x89d99a,1);
return s.ret(0);
}
}
Transfer fn_89d9a0(Machine& m,u32 pc){
switch(pc){
case 0x89d9a0:goto L89d9a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9a0:
// guest 0x89d9a0
{
Step s(m,0x89d9a0,10);
s.store(0xa0d64cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d9aa
{
Step s(m,0x89d9aa,1);
return s.ret(0);
}
}
Transfer fn_89d9b0(Machine& m,u32 pc){
switch(pc){
case 0x89d9b0:goto L89d9b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9b0:
// guest 0x89d9b0
{
Step s(m,0x89d9b0,10);
s.store(0xa0d66cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d9ba
{
Step s(m,0x89d9ba,1);
return s.ret(0);
}
}
Transfer fn_89d9c0(Machine& m,u32 pc){
switch(pc){
case 0x89d9c0:goto L89d9c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9c0:
// guest 0x89d9c0
{
Step s(m,0x89d9c0,10);
s.store(0xa0d684u,4,0x8ace14u);
s.retire();
}
// guest 0x89d9ca
{
Step s(m,0x89d9ca,1);
return s.ret(0);
}
}
Transfer fn_89d9d0(Machine& m,u32 pc){
switch(pc){
case 0x89d9d0:goto L89d9d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9d0:
// guest 0x89d9d0
{
Step s(m,0x89d9d0,10);
s.store(0xa0d68cu,4,0x8ace14u);
s.retire();
}
// guest 0x89d9da
{
Step s(m,0x89d9da,1);
return s.ret(0);
}
}
Transfer fn_89d9e0(Machine& m,u32 pc){
switch(pc){
case 0x89d9e0:goto L89d9e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9e0:
// guest 0x89d9e0
{
Step s(m,0x89d9e0,10);
s.store(0xa0d694u,4,0x8ace14u);
s.retire();
}
// guest 0x89d9ea
{
Step s(m,0x89d9ea,1);
return s.ret(0);
}
}
Transfer fn_89d9f0(Machine& m,u32 pc){
switch(pc){
case 0x89d9f0:goto L89d9f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89d9f0:
// guest 0x89d9f0
{
Step s(m,0x89d9f0,10);
s.store(0xa0d6a4u,4,0x8ace14u);
s.retire();
}
// guest 0x89d9fa
{
Step s(m,0x89d9fa,1);
return s.ret(0);
}
}
Transfer fn_89da00(Machine& m,u32 pc){
switch(pc){
case 0x89da00:goto L89da00;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da00:
// guest 0x89da00
{
Step s(m,0x89da00,10);
s.store(0xa0d6acu,4,0x8ace14u);
s.retire();
}
// guest 0x89da0a
{
Step s(m,0x89da0a,1);
return s.ret(0);
}
}
Transfer fn_89da10(Machine& m,u32 pc){
switch(pc){
case 0x89da10:goto L89da10;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da10:
// guest 0x89da10
{
Step s(m,0x89da10,10);
s.store(0xa0d6b4u,4,0x8ace14u);
s.retire();
}
// guest 0x89da1a
{
Step s(m,0x89da1a,1);
return s.ret(0);
}
}
Transfer fn_89da20(Machine& m,u32 pc){
switch(pc){
case 0x89da20:goto L89da20;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da20:
// guest 0x89da20
{
Step s(m,0x89da20,10);
s.store(0xa0d6bcu,4,0x8ace14u);
s.retire();
}
// guest 0x89da2a
{
Step s(m,0x89da2a,1);
return s.ret(0);
}
}
Transfer fn_89da30(Machine& m,u32 pc){
switch(pc){
case 0x89da30:goto L89da30;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da30:
// guest 0x89da30
{
Step s(m,0x89da30,10);
s.store(0xa0d6c4u,4,0x8ace14u);
s.retire();
}
// guest 0x89da3a
{
Step s(m,0x89da3a,1);
return s.ret(0);
}
}
Transfer fn_89da40(Machine& m,u32 pc){
switch(pc){
case 0x89da40:goto L89da40;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da40:
// guest 0x89da40
{
Step s(m,0x89da40,10);
s.store(0xa0d6ccu,4,0x8ace14u);
s.retire();
}
// guest 0x89da4a
{
Step s(m,0x89da4a,1);
return s.ret(0);
}
}
Transfer fn_89da50(Machine& m,u32 pc){
switch(pc){
case 0x89da50:goto L89da50;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da50:
// guest 0x89da50
{
Step s(m,0x89da50,10);
s.store(0xa0d6d4u,4,0x8ace14u);
s.retire();
}
// guest 0x89da5a
{
Step s(m,0x89da5a,1);
return s.ret(0);
}
}
Transfer fn_89da60(Machine& m,u32 pc){
switch(pc){
case 0x89da60:goto L89da60;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da60:
// guest 0x89da60
{
Step s(m,0x89da60,10);
s.store(0xa0d6dcu,4,0x8ace14u);
s.retire();
}
// guest 0x89da6a
{
Step s(m,0x89da6a,1);
return s.ret(0);
}
}
Transfer fn_89da70(Machine& m,u32 pc){
switch(pc){
case 0x89da70:goto L89da70;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da70:
// guest 0x89da70
{
Step s(m,0x89da70,10);
s.store(0xa0d6e4u,4,0x8ace14u);
s.retire();
}
// guest 0x89da7a
{
Step s(m,0x89da7a,1);
return s.ret(0);
}
}
Transfer fn_89da80(Machine& m,u32 pc){
switch(pc){
case 0x89da80:goto L89da80;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da80:
// guest 0x89da80
{
Step s(m,0x89da80,10);
s.store(0xa0d6ecu,4,0x8ace14u);
s.retire();
}
// guest 0x89da8a
{
Step s(m,0x89da8a,1);
return s.ret(0);
}
}
Transfer fn_89da90(Machine& m,u32 pc){
switch(pc){
case 0x89da90:goto L89da90;
default: throw Fault{Stop::unknown_pc,pc};
}
L89da90:
// guest 0x89da90
{
Step s(m,0x89da90,10);
s.store(0xa0d6f4u,4,0x8ace14u);
s.retire();
}
// guest 0x89da9a
{
Step s(m,0x89da9a,1);
return s.ret(0);
}
}
Transfer fn_89daa0(Machine& m,u32 pc){
switch(pc){
case 0x89daa0:goto L89daa0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89daa0:
// guest 0x89daa0
{
Step s(m,0x89daa0,10);
s.store(0xa0d6fcu,4,0x8ace14u);
s.retire();
}
// guest 0x89daaa
{
Step s(m,0x89daaa,1);
return s.ret(0);
}
}
Transfer fn_89dab0(Machine& m,u32 pc){
switch(pc){
case 0x89dab0:goto L89dab0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dab0:
// guest 0x89dab0
{
Step s(m,0x89dab0,10);
s.store(0xa0d704u,4,0x8ace14u);
s.retire();
}
// guest 0x89daba
{
Step s(m,0x89daba,1);
return s.ret(0);
}
}
Transfer fn_89dac0(Machine& m,u32 pc){
switch(pc){
case 0x89dac0:goto L89dac0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dac0:
// guest 0x89dac0
{
Step s(m,0x89dac0,10);
s.store(0xa0d70cu,4,0x8ace14u);
s.retire();
}
// guest 0x89daca
{
Step s(m,0x89daca,1);
return s.ret(0);
}
}
Transfer fn_89dad0(Machine& m,u32 pc){
switch(pc){
case 0x89dad0:goto L89dad0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dad0:
// guest 0x89dad0
{
Step s(m,0x89dad0,10);
s.store(0xa0d714u,4,0x8ace14u);
s.retire();
}
// guest 0x89dada
{
Step s(m,0x89dada,1);
return s.ret(0);
}
}
Transfer fn_89dae0(Machine& m,u32 pc){
switch(pc){
case 0x89dae0:goto L89dae0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dae0:
// guest 0x89dae0
{
Step s(m,0x89dae0,10);
s.store(0xa0d71cu,4,0x8ace14u);
s.retire();
}
// guest 0x89daea
{
Step s(m,0x89daea,1);
return s.ret(0);
}
}
Transfer fn_89daf0(Machine& m,u32 pc){
switch(pc){
case 0x89daf0:goto L89daf0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89daf0:
// guest 0x89daf0
{
Step s(m,0x89daf0,10);
s.store(0xa0d724u,4,0x8ace14u);
s.retire();
}
// guest 0x89dafa
{
Step s(m,0x89dafa,1);
return s.ret(0);
}
}
Transfer fn_89db00(Machine& m,u32 pc){
switch(pc){
case 0x89db00:goto L89db00;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db00:
// guest 0x89db00
{
Step s(m,0x89db00,10);
s.store(0xa0d72cu,4,0x8ace14u);
s.retire();
}
// guest 0x89db0a
{
Step s(m,0x89db0a,1);
return s.ret(0);
}
}
Transfer fn_89db10(Machine& m,u32 pc){
switch(pc){
case 0x89db10:goto L89db10;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db10:
// guest 0x89db10
{
Step s(m,0x89db10,10);
s.store(0xa0d734u,4,0x8ace14u);
s.retire();
}
// guest 0x89db1a
{
Step s(m,0x89db1a,1);
return s.ret(0);
}
}
Transfer fn_89db20(Machine& m,u32 pc){
switch(pc){
case 0x89db20:goto L89db20;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db20:
// guest 0x89db20
{
Step s(m,0x89db20,10);
s.store(0xa0d73cu,4,0x8ace14u);
s.retire();
}
// guest 0x89db2a
{
Step s(m,0x89db2a,1);
return s.ret(0);
}
}
Transfer fn_89db30(Machine& m,u32 pc){
switch(pc){
case 0x89db30:goto L89db30;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db30:
// guest 0x89db30
{
Step s(m,0x89db30,10);
s.store(0xa0d744u,4,0x8ace14u);
s.retire();
}
// guest 0x89db3a
{
Step s(m,0x89db3a,1);
return s.ret(0);
}
}
Transfer fn_89db40(Machine& m,u32 pc){
switch(pc){
case 0x89db40:goto L89db40;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db40:
// guest 0x89db40
{
Step s(m,0x89db40,10);
s.store(0xa0d74cu,4,0x8ace14u);
s.retire();
}
// guest 0x89db4a
{
Step s(m,0x89db4a,1);
return s.ret(0);
}
}
Transfer fn_89db50(Machine& m,u32 pc){
switch(pc){
case 0x89db50:goto L89db50;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db50:
// guest 0x89db50
{
Step s(m,0x89db50,10);
s.store(0xa0d754u,4,0x8ace14u);
s.retire();
}
// guest 0x89db5a
{
Step s(m,0x89db5a,1);
return s.ret(0);
}
}
Transfer fn_89db60(Machine& m,u32 pc){
switch(pc){
case 0x89db60:goto L89db60;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db60:
// guest 0x89db60
{
Step s(m,0x89db60,10);
s.store(0xa0d75cu,4,0x8ace14u);
s.retire();
}
// guest 0x89db6a
{
Step s(m,0x89db6a,1);
return s.ret(0);
}
}
Transfer fn_89db70(Machine& m,u32 pc){
switch(pc){
case 0x89db70:goto L89db70;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db70:
// guest 0x89db70
{
Step s(m,0x89db70,10);
s.store(0xa0d764u,4,0x8ace14u);
s.retire();
}
// guest 0x89db7a
{
Step s(m,0x89db7a,1);
return s.ret(0);
}
}
Transfer fn_89db80(Machine& m,u32 pc){
switch(pc){
case 0x89db80:goto L89db80;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db80:
// guest 0x89db80
{
Step s(m,0x89db80,10);
s.store(0xa0d76cu,4,0x8ace14u);
s.retire();
}
// guest 0x89db8a
{
Step s(m,0x89db8a,1);
return s.ret(0);
}
}
Transfer fn_89db90(Machine& m,u32 pc){
switch(pc){
case 0x89db90:goto L89db90;
default: throw Fault{Stop::unknown_pc,pc};
}
L89db90:
// guest 0x89db90
{
Step s(m,0x89db90,10);
s.store(0xa0d774u,4,0x8ace14u);
s.retire();
}
// guest 0x89db9a
{
Step s(m,0x89db9a,1);
return s.ret(0);
}
}
Transfer fn_89dba0(Machine& m,u32 pc){
switch(pc){
case 0x89dba0:goto L89dba0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dba0:
// guest 0x89dba0
{
Step s(m,0x89dba0,10);
s.store(0xa0d77cu,4,0x8ace14u);
s.retire();
}
// guest 0x89dbaa
{
Step s(m,0x89dbaa,1);
return s.ret(0);
}
}
Transfer fn_89dbb0(Machine& m,u32 pc){
switch(pc){
case 0x89dbb0:goto L89dbb0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dbb0:
// guest 0x89dbb0
{
Step s(m,0x89dbb0,10);
s.store(0xa0d784u,4,0x8ace14u);
s.retire();
}
// guest 0x89dbba
{
Step s(m,0x89dbba,1);
return s.ret(0);
}
}
Transfer fn_89dbc0(Machine& m,u32 pc){
switch(pc){
case 0x89dbc0:goto L89dbc0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dbc0:
// guest 0x89dbc0
{
Step s(m,0x89dbc0,10);
s.store(0xa0d78cu,4,0x8ace14u);
s.retire();
}
// guest 0x89dbca
{
Step s(m,0x89dbca,1);
return s.ret(0);
}
}
Transfer fn_89dbd0(Machine& m,u32 pc){
switch(pc){
case 0x89dbd0:goto L89dbd0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dbd0:
// guest 0x89dbd0
{
Step s(m,0x89dbd0,10);
s.store(0xa0d794u,4,0x8ace14u);
s.retire();
}
// guest 0x89dbda
{
Step s(m,0x89dbda,1);
return s.ret(0);
}
}
Transfer fn_89dbe0(Machine& m,u32 pc){
switch(pc){
case 0x89dbe0:goto L89dbe0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dbe0:
// guest 0x89dbe0
{
Step s(m,0x89dbe0,10);
s.store(0xa0d79cu,4,0x8ace14u);
s.retire();
}
// guest 0x89dbea
{
Step s(m,0x89dbea,1);
return s.ret(0);
}
}
Transfer fn_89dbf0(Machine& m,u32 pc){
switch(pc){
case 0x89dbf0:goto L89dbf0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dbf0:
// guest 0x89dbf0
{
Step s(m,0x89dbf0,10);
s.store(0xa0d7a4u,4,0x8ace14u);
s.retire();
}
// guest 0x89dbfa
{
Step s(m,0x89dbfa,1);
return s.ret(0);
}
}
Transfer fn_89dc00(Machine& m,u32 pc){
switch(pc){
case 0x89dc00:goto L89dc00;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc00:
// guest 0x89dc00
{
Step s(m,0x89dc00,10);
s.store(0xa0d7acu,4,0x8ace14u);
s.retire();
}
// guest 0x89dc0a
{
Step s(m,0x89dc0a,1);
return s.ret(0);
}
}
Transfer fn_89dc10(Machine& m,u32 pc){
switch(pc){
case 0x89dc10:goto L89dc10;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc10:
// guest 0x89dc10
{
Step s(m,0x89dc10,10);
s.store(0xa0d7b4u,4,0x8ace14u);
s.retire();
}
// guest 0x89dc1a
{
Step s(m,0x89dc1a,1);
return s.ret(0);
}
}
Transfer fn_89dc20(Machine& m,u32 pc){
switch(pc){
case 0x89dc20:goto L89dc20;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc20:
// guest 0x89dc20
{
Step s(m,0x89dc20,10);
s.store(0xa0d7bcu,4,0x8ace14u);
s.retire();
}
// guest 0x89dc2a
{
Step s(m,0x89dc2a,1);
return s.ret(0);
}
}
Transfer fn_89dc30(Machine& m,u32 pc){
switch(pc){
case 0x89dc30:goto L89dc30;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc30:
// guest 0x89dc30
{
Step s(m,0x89dc30,10);
s.store(0xa0d7c4u,4,0x8ace14u);
s.retire();
}
// guest 0x89dc3a
{
Step s(m,0x89dc3a,1);
return s.ret(0);
}
}
Transfer fn_89dc40(Machine& m,u32 pc){
switch(pc){
case 0x89dc40:goto L89dc40;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc40:
// guest 0x89dc40
{
Step s(m,0x89dc40,10);
s.store(0xa0d7ccu,4,0x8ace14u);
s.retire();
}
// guest 0x89dc4a
{
Step s(m,0x89dc4a,1);
return s.ret(0);
}
}
Transfer fn_89dc50(Machine& m,u32 pc){
switch(pc){
case 0x89dc50:goto L89dc50;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc50:
// guest 0x89dc50
{
Step s(m,0x89dc50,10);
s.store(0xa0d7d4u,4,0x8ace14u);
s.retire();
}
// guest 0x89dc5a
{
Step s(m,0x89dc5a,1);
return s.ret(0);
}
}
Transfer fn_89dc60(Machine& m,u32 pc){
switch(pc){
case 0x89dc60:goto L89dc60;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc60:
// guest 0x89dc60
{
Step s(m,0x89dc60,10);
s.store(0xa0d7f4u,4,0x8ace14u);
s.retire();
}
// guest 0x89dc6a
{
Step s(m,0x89dc6a,1);
return s.ret(0);
}
}
Transfer fn_89dc70(Machine& m,u32 pc){
switch(pc){
case 0x89dc70:goto L89dc70;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc70:
// guest 0x89dc70
{
Step s(m,0x89dc70,10);
s.store(0xa0d7fcu,4,0x8ace14u);
s.retire();
}
// guest 0x89dc7a
{
Step s(m,0x89dc7a,1);
return s.ret(0);
}
}
Transfer fn_89dc80(Machine& m,u32 pc){
switch(pc){
case 0x89dc80:goto L89dc80;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc80:
// guest 0x89dc80
{
Step s(m,0x89dc80,10);
s.store(0xa0d80cu,4,0x8ace14u);
s.retire();
}
// guest 0x89dc8a
{
Step s(m,0x89dc8a,1);
return s.ret(0);
}
}
Transfer fn_89dc90(Machine& m,u32 pc){
switch(pc){
case 0x89dc90:goto L89dc90;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dc90:
// guest 0x89dc90
{
Step s(m,0x89dc90,10);
s.store(0xa0d814u,4,0x8ace14u);
s.retire();
}
// guest 0x89dc9a
{
Step s(m,0x89dc9a,1);
return s.ret(0);
}
}
Transfer fn_89dca0(Machine& m,u32 pc){
switch(pc){
case 0x89dca0:goto L89dca0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dca0:
// guest 0x89dca0
{
Step s(m,0x89dca0,10);
s.store(0xa0d81cu,4,0x8ace14u);
s.retire();
}
// guest 0x89dcaa
{
Step s(m,0x89dcaa,1);
return s.ret(0);
}
}
Transfer fn_89dcb0(Machine& m,u32 pc){
switch(pc){
case 0x89dcb0:goto L89dcb0;
case 0x89dcbf:goto L89dcbf;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dcb0:
// guest 0x89dcb0
{
Step s(m,0x89dcb0,5);
s.put(0,4,s.load(0xa5638cu,4));
s.retire();
}
// guest 0x89dcb5
{
Step s(m,0x89dcb5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89dcb7
{
Step s(m,0x89dcb7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89dcc2;
}
// guest 0x89dcb9
{
Step s(m,0x89dcb9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89dcba
{
Step s(m,0x89dcba,5);
return s.call(0x89dcb0,0x694fc6,0x89dcbf);
}
L89dcbf:
// guest 0x89dcbf
{
Step s(m,0x89dcbf,3);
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
L89dcc2:
// guest 0x89dcc2
{
Step s(m,0x89dcc2,10);
s.store(0xa5638cu,4,0x0u);
s.retire();
}
// guest 0x89dccc
{
Step s(m,0x89dccc,10);
s.store(0xa56390u,4,0x0u);
s.retire();
}
// guest 0x89dcd6
{
Step s(m,0x89dcd6,10);
s.store(0xa56394u,4,0x0u);
s.retire();
}
// guest 0x89dce0
{
Step s(m,0x89dce0,1);
return s.ret(0);
}
}
Transfer fn_89dde0(Machine& m,u32 pc){
switch(pc){
case 0x89dde0:goto L89dde0;
case 0x89ddef:goto L89ddef;
default: throw Fault{Stop::unknown_pc,pc};
}
L89dde0:
// guest 0x89dde0
{
Step s(m,0x89dde0,5);
s.put(0,4,s.load(0xa56590u,4));
s.retire();
}
// guest 0x89dde5
{
Step s(m,0x89dde5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89dde7
{
Step s(m,0x89dde7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89ddf2;
}
// guest 0x89dde9
{
Step s(m,0x89dde9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ddea
{
Step s(m,0x89ddea,5);
return s.call(0x89dde0,0x694fc6,0x89ddef);
}
L89ddef:
// guest 0x89ddef
{
Step s(m,0x89ddef,3);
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
L89ddf2:
// guest 0x89ddf2
{
Step s(m,0x89ddf2,10);
s.store(0xa56590u,4,0x0u);
s.retire();
}
// guest 0x89ddfc
{
Step s(m,0x89ddfc,10);
s.store(0xa56594u,4,0x0u);
s.retire();
}
// guest 0x89de06
{
Step s(m,0x89de06,10);
s.store(0xa56598u,4,0x0u);
s.retire();
}
// guest 0x89de10
{
Step s(m,0x89de10,1);
return s.ret(0);
}
}
Transfer fn_89de40(Machine& m,u32 pc){
switch(pc){
case 0x89de40:goto L89de40;
case 0x89de4f:goto L89de4f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89de40:
// guest 0x89de40
{
Step s(m,0x89de40,5);
s.put(0,4,s.load(0xa56608u,4));
s.retire();
}
// guest 0x89de45
{
Step s(m,0x89de45,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89de47
{
Step s(m,0x89de47,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89de52;
}
// guest 0x89de49
{
Step s(m,0x89de49,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89de4a
{
Step s(m,0x89de4a,5);
return s.call(0x89de40,0x694fc6,0x89de4f);
}
L89de4f:
// guest 0x89de4f
{
Step s(m,0x89de4f,3);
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
L89de52:
// guest 0x89de52
{
Step s(m,0x89de52,10);
s.store(0xa56608u,4,0x0u);
s.retire();
}
// guest 0x89de5c
{
Step s(m,0x89de5c,10);
s.store(0xa5660cu,4,0x0u);
s.retire();
}
// guest 0x89de66
{
Step s(m,0x89de66,10);
s.store(0xa56610u,4,0x0u);
s.retire();
}
// guest 0x89de70
{
Step s(m,0x89de70,1);
return s.ret(0);
}
}
Transfer fn_89e2c0(Machine& m,u32 pc){
switch(pc){
case 0x89e2c0:goto L89e2c0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e2c0:
// guest 0x89e2c0
{
Step s(m,0x89e2c0,10);
s.store(0xa0e5f0u,4,0x8b2038u);
s.retire();
}
// guest 0x89e2ca
{
Step s(m,0x89e2ca,1);
return s.ret(0);
}
}
Transfer fn_89e350(Machine& m,u32 pc){
switch(pc){
case 0x89e350:goto L89e350;
case 0x89e369:goto L89e369;
case 0x89e375:goto L89e375;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e350:
// guest 0x89e350
{
Step s(m,0x89e350,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e351
{
Step s(m,0x89e351,5);
s.put(0,4,s.load(0xa57184u,4));
s.retire();
}
// guest 0x89e356
{
Step s(m,0x89e356,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89e358
{
Step s(m,0x89e358,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e359
{
Step s(m,0x89e359,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e35a
{
Step s(m,0x89e35a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89e35e
{
Step s(m,0x89e35e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e35f
{
Step s(m,0x89e35f,5);
s.put(4,4,0xa57180u);
s.retire();
}
// guest 0x89e364
{
Step s(m,0x89e364,5);
return s.call(0x89e350,0x49a620,0x89e369);
}
L89e369:
// guest 0x89e369
{
Step s(m,0x89e369,6);
s.put(4,4,s.load(0xa57184u,4));
s.retire();
}
// guest 0x89e36f
{
Step s(m,0x89e36f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e370
{
Step s(m,0x89e370,5);
return s.call(0x89e350,0x694fc6,0x89e375);
}
L89e375:
// guest 0x89e375
{
Step s(m,0x89e375,2);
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
// guest 0x89e377
{
Step s(m,0x89e377,5);
s.store(0xa57184u,4,s.reg(0,4));
s.retire();
}
// guest 0x89e37c
{
Step s(m,0x89e37c,5);
s.store(0xa57188u,4,s.reg(0,4));
s.retire();
}
// guest 0x89e381
{
Step s(m,0x89e381,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89e384
{
Step s(m,0x89e384,1);
return s.ret(0);
}
}
Transfer fn_89e560(Machine& m,u32 pc){
switch(pc){
case 0x89e560:goto L89e560;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e560:
// guest 0x89e560
{
Step s(m,0x89e560,10);
s.store(0xa0f1b8u,4,0x8b3b0cu);
s.retire();
}
// guest 0x89e56a
{
Step s(m,0x89e56a,1);
return s.ret(0);
}
}
Transfer fn_89e7d0(Machine& m,u32 pc){
switch(pc){
case 0x89e7d0:goto L89e7d0;
case 0x89e7df:goto L89e7df;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e7d0:
// guest 0x89e7d0
{
Step s(m,0x89e7d0,5);
s.put(0,4,s.load(0xa59024u,4));
s.retire();
}
// guest 0x89e7d5
{
Step s(m,0x89e7d5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89e7d7
{
Step s(m,0x89e7d7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89e7e2;
}
// guest 0x89e7d9
{
Step s(m,0x89e7d9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e7da
{
Step s(m,0x89e7da,5);
return s.call(0x89e7d0,0x694fc6,0x89e7df);
}
L89e7df:
// guest 0x89e7df
{
Step s(m,0x89e7df,3);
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
L89e7e2:
// guest 0x89e7e2
{
Step s(m,0x89e7e2,10);
s.store(0xa59024u,4,0x0u);
s.retire();
}
// guest 0x89e7ec
{
Step s(m,0x89e7ec,10);
s.store(0xa59028u,4,0x0u);
s.retire();
}
// guest 0x89e7f6
{
Step s(m,0x89e7f6,10);
s.store(0xa5902cu,4,0x0u);
s.retire();
}
// guest 0x89e800
{
Step s(m,0x89e800,1);
return s.ret(0);
}
}
Transfer fn_89e810(Machine& m,u32 pc){
switch(pc){
case 0x89e810:goto L89e810;
case 0x89e81f:goto L89e81f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e810:
// guest 0x89e810
{
Step s(m,0x89e810,5);
s.put(0,4,s.load(0xa59034u,4));
s.retire();
}
// guest 0x89e815
{
Step s(m,0x89e815,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89e817
{
Step s(m,0x89e817,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89e822;
}
// guest 0x89e819
{
Step s(m,0x89e819,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e81a
{
Step s(m,0x89e81a,5);
return s.call(0x89e810,0x694fc6,0x89e81f);
}
L89e81f:
// guest 0x89e81f
{
Step s(m,0x89e81f,3);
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
L89e822:
// guest 0x89e822
{
Step s(m,0x89e822,10);
s.store(0xa59034u,4,0x0u);
s.retire();
}
// guest 0x89e82c
{
Step s(m,0x89e82c,10);
s.store(0xa59038u,4,0x0u);
s.retire();
}
// guest 0x89e836
{
Step s(m,0x89e836,10);
s.store(0xa5903cu,4,0x0u);
s.retire();
}
// guest 0x89e840
{
Step s(m,0x89e840,1);
return s.ret(0);
}
}
Transfer fn_89e850(Machine& m,u32 pc){
switch(pc){
case 0x89e850:goto L89e850;
case 0x89e85f:goto L89e85f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89e850:
// guest 0x89e850
{
Step s(m,0x89e850,5);
s.put(0,4,s.load(0xa59044u,4));
s.retire();
}
// guest 0x89e855
{
Step s(m,0x89e855,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89e857
{
Step s(m,0x89e857,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89e862;
}
// guest 0x89e859
{
Step s(m,0x89e859,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89e85a
{
Step s(m,0x89e85a,5);
return s.call(0x89e850,0x694fc6,0x89e85f);
}
L89e85f:
// guest 0x89e85f
{
Step s(m,0x89e85f,3);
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
L89e862:
// guest 0x89e862
{
Step s(m,0x89e862,10);
s.store(0xa59044u,4,0x0u);
s.retire();
}
// guest 0x89e86c
{
Step s(m,0x89e86c,10);
s.store(0xa59048u,4,0x0u);
s.retire();
}
// guest 0x89e876
{
Step s(m,0x89e876,10);
s.store(0xa5904cu,4,0x0u);
s.retire();
}
// guest 0x89e880
{
Step s(m,0x89e880,1);
return s.ret(0);
}
}
Transfer fn_89ea90(Machine& m,u32 pc){
switch(pc){
case 0x89ea90:goto L89ea90;
case 0x89ea9f:goto L89ea9f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ea90:
// guest 0x89ea90
{
Step s(m,0x89ea90,5);
s.put(0,4,s.load(0xa5923cu,4));
s.retire();
}
// guest 0x89ea95
{
Step s(m,0x89ea95,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89ea97
{
Step s(m,0x89ea97,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89eaa2;
}
// guest 0x89ea99
{
Step s(m,0x89ea99,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ea9a
{
Step s(m,0x89ea9a,5);
return s.call(0x89ea90,0x694fc6,0x89ea9f);
}
L89ea9f:
// guest 0x89ea9f
{
Step s(m,0x89ea9f,3);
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
L89eaa2:
// guest 0x89eaa2
{
Step s(m,0x89eaa2,10);
s.store(0xa5923cu,4,0x0u);
s.retire();
}
// guest 0x89eaac
{
Step s(m,0x89eaac,10);
s.store(0xa59240u,4,0x0u);
s.retire();
}
// guest 0x89eab6
{
Step s(m,0x89eab6,10);
s.store(0xa59244u,4,0x0u);
s.retire();
}
// guest 0x89eac0
{
Step s(m,0x89eac0,1);
return s.ret(0);
}
}
Transfer fn_89ead0(Machine& m,u32 pc){
switch(pc){
case 0x89ead0:goto L89ead0;
case 0x89eae9:goto L89eae9;
case 0x89eaf5:goto L89eaf5;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ead0:
// guest 0x89ead0
{
Step s(m,0x89ead0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ead1
{
Step s(m,0x89ead1,5);
s.put(0,4,s.load(0xa59228u,4));
s.retire();
}
// guest 0x89ead6
{
Step s(m,0x89ead6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89ead8
{
Step s(m,0x89ead8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ead9
{
Step s(m,0x89ead9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eada
{
Step s(m,0x89eada,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89eade
{
Step s(m,0x89eade,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eadf
{
Step s(m,0x89eadf,5);
s.put(4,4,0xa59224u);
s.retire();
}
// guest 0x89eae4
{
Step s(m,0x89eae4,5);
return s.call(0x89ead0,0x4caa10,0x89eae9);
}
L89eae9:
// guest 0x89eae9
{
Step s(m,0x89eae9,6);
s.put(4,4,s.load(0xa59228u,4));
s.retire();
}
// guest 0x89eaef
{
Step s(m,0x89eaef,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eaf0
{
Step s(m,0x89eaf0,5);
return s.call(0x89ead0,0x694fc6,0x89eaf5);
}
L89eaf5:
// guest 0x89eaf5
{
Step s(m,0x89eaf5,2);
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
// guest 0x89eaf7
{
Step s(m,0x89eaf7,5);
s.store(0xa59228u,4,s.reg(0,4));
s.retire();
}
// guest 0x89eafc
{
Step s(m,0x89eafc,5);
s.store(0xa5922cu,4,s.reg(0,4));
s.retire();
}
// guest 0x89eb01
{
Step s(m,0x89eb01,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89eb04
{
Step s(m,0x89eb04,1);
return s.ret(0);
}
}
Transfer fn_89eb20(Machine& m,u32 pc){
switch(pc){
case 0x89eb20:goto L89eb20;
case 0x89eb2f:goto L89eb2f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89eb20:
// guest 0x89eb20
{
Step s(m,0x89eb20,5);
s.put(0,4,s.load(0xa0f338u,4));
s.retire();
}
// guest 0x89eb25
{
Step s(m,0x89eb25,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89eb27
{
Step s(m,0x89eb27,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89eb32;
}
// guest 0x89eb29
{
Step s(m,0x89eb29,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eb2a
{
Step s(m,0x89eb2a,5);
return s.call(0x89eb20,0x694fc6,0x89eb2f);
}
L89eb2f:
// guest 0x89eb2f
{
Step s(m,0x89eb2f,3);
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
L89eb32:
// guest 0x89eb32
{
Step s(m,0x89eb32,10);
s.store(0xa0f338u,4,0x0u);
s.retire();
}
// guest 0x89eb3c
{
Step s(m,0x89eb3c,10);
s.store(0xa0f33cu,4,0x0u);
s.retire();
}
// guest 0x89eb46
{
Step s(m,0x89eb46,10);
s.store(0xa0f340u,4,0x0u);
s.retire();
}
// guest 0x89eb50
{
Step s(m,0x89eb50,1);
return s.ret(0);
}
}
Transfer fn_89ebb0(Machine& m,u32 pc){
switch(pc){
case 0x89ebb0:goto L89ebb0;
case 0x89ebbf:goto L89ebbf;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ebb0:
// guest 0x89ebb0
{
Step s(m,0x89ebb0,5);
s.put(0,4,s.load(0xa593fcu,4));
s.retire();
}
// guest 0x89ebb5
{
Step s(m,0x89ebb5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89ebb7
{
Step s(m,0x89ebb7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89ebc2;
}
// guest 0x89ebb9
{
Step s(m,0x89ebb9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ebba
{
Step s(m,0x89ebba,5);
return s.call(0x89ebb0,0x694fc6,0x89ebbf);
}
L89ebbf:
// guest 0x89ebbf
{
Step s(m,0x89ebbf,3);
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
L89ebc2:
// guest 0x89ebc2
{
Step s(m,0x89ebc2,10);
s.store(0xa593fcu,4,0x0u);
s.retire();
}
// guest 0x89ebcc
{
Step s(m,0x89ebcc,10);
s.store(0xa59400u,4,0x0u);
s.retire();
}
// guest 0x89ebd6
{
Step s(m,0x89ebd6,10);
s.store(0xa59404u,4,0x0u);
s.retire();
}
// guest 0x89ebe0
{
Step s(m,0x89ebe0,1);
return s.ret(0);
}
}
Transfer fn_89ed40(Machine& m,u32 pc){
switch(pc){
case 0x89ed40:goto L89ed40;
case 0x89ed52:goto L89ed52;
case 0x89ed71:goto L89ed71;
case 0x89ed7c:goto L89ed7c;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ed40:
// guest 0x89ed40
{
Step s(m,0x89ed40,5);
s.put(0,4,s.load(0xa596e0u,4));
s.retire();
}
// guest 0x89ed45
{
Step s(m,0x89ed45,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ed46
{
Step s(m,0x89ed46,2);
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
// guest 0x89ed48
{
Step s(m,0x89ed48,2);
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
// guest 0x89ed4a
{
Step s(m,0x89ed4a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89ed55;
}
// guest 0x89ed4c
{
Step s(m,0x89ed4c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ed4d
{
Step s(m,0x89ed4d,5);
return s.call(0x89ed40,0x694fc6,0x89ed52);
}
L89ed52:
// guest 0x89ed52
{
Step s(m,0x89ed52,3);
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
L89ed55:
// guest 0x89ed55
{
Step s(m,0x89ed55,5);
s.put(4,4,0xa596d0u);
s.retire();
}
// guest 0x89ed5a
{
Step s(m,0x89ed5a,6);
s.store(0xa596e0u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ed60
{
Step s(m,0x89ed60,6);
s.store(0xa596e4u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ed66
{
Step s(m,0x89ed66,6);
s.store(0xa596e8u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ed6c
{
Step s(m,0x89ed6c,5);
return s.call(0x89ed40,0x4e3350,0x89ed71);
}
L89ed71:
// guest 0x89ed71
{
Step s(m,0x89ed71,5);
s.put(0,4,s.load(0xa596d4u,4));
s.retire();
}
// guest 0x89ed76
{
Step s(m,0x89ed76,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ed77
{
Step s(m,0x89ed77,5);
return s.call(0x89ed40,0x694fc6,0x89ed7c);
}
L89ed7c:
// guest 0x89ed7c
{
Step s(m,0x89ed7c,3);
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
// guest 0x89ed7f
{
Step s(m,0x89ed7f,6);
s.store(0xa596d4u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ed85
{
Step s(m,0x89ed85,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x89ed86
{
Step s(m,0x89ed86,1);
return s.ret(0);
}
}
Transfer fn_89eed0(Machine& m,u32 pc){
switch(pc){
case 0x89eed0:goto L89eed0;
case 0x89eedb:goto L89eedb;
case 0x89eeec:goto L89eeec;
case 0x89ef10:goto L89ef10;
default: throw Fault{Stop::unknown_pc,pc};
}
L89eed0:
// guest 0x89eed0
{
Step s(m,0x89eed0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eed1
{
Step s(m,0x89eed1,5);
s.put(4,4,0xa59884u);
s.retire();
}
// guest 0x89eed6
{
Step s(m,0x89eed6,5);
return s.call(0x89eed0,0x4e9210,0x89eedb);
}
L89eedb:
// guest 0x89eedb
{
Step s(m,0x89eedb,5);
s.put(0,4,s.load(0xa59898u,4));
s.retire();
}
// guest 0x89eee0
{
Step s(m,0x89eee0,2);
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
// guest 0x89eee2
{
Step s(m,0x89eee2,2);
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
// guest 0x89eee4
{
Step s(m,0x89eee4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89eeef;
}
// guest 0x89eee6
{
Step s(m,0x89eee6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89eee7
{
Step s(m,0x89eee7,5);
return s.call(0x89eed0,0x694fc6,0x89eeec);
}
L89eeec:
// guest 0x89eeec
{
Step s(m,0x89eeec,3);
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
L89eeef:
// guest 0x89eeef
{
Step s(m,0x89eeef,5);
s.put(0,4,s.load(0xa59888u,4));
s.retire();
}
// guest 0x89eef4
{
Step s(m,0x89eef4,2);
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
// guest 0x89eef6
{
Step s(m,0x89eef6,6);
s.store(0xa59898u,4,s.reg(24,4));
s.retire();
}
// guest 0x89eefc
{
Step s(m,0x89eefc,6);
s.store(0xa5989cu,4,s.reg(24,4));
s.retire();
}
// guest 0x89ef02
{
Step s(m,0x89ef02,6);
s.store(0xa598a0u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ef08
{
Step s(m,0x89ef08,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89ef13;
}
// guest 0x89ef0a
{
Step s(m,0x89ef0a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ef0b
{
Step s(m,0x89ef0b,5);
return s.call(0x89eed0,0x694fc6,0x89ef10);
}
L89ef10:
// guest 0x89ef10
{
Step s(m,0x89ef10,3);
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
L89ef13:
// guest 0x89ef13
{
Step s(m,0x89ef13,6);
s.store(0xa59888u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ef19
{
Step s(m,0x89ef19,6);
s.store(0xa5988cu,4,s.reg(24,4));
s.retire();
}
// guest 0x89ef1f
{
Step s(m,0x89ef1f,6);
s.store(0xa59890u,4,s.reg(24,4));
s.retire();
}
// guest 0x89ef25
{
Step s(m,0x89ef25,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x89ef26
{
Step s(m,0x89ef26,1);
return s.ret(0);
}
}
Transfer fn_89efa0(Machine& m,u32 pc){
switch(pc){
case 0x89efa0:goto L89efa0;
case 0x89efb9:goto L89efb9;
case 0x89efc5:goto L89efc5;
default: throw Fault{Stop::unknown_pc,pc};
}
L89efa0:
// guest 0x89efa0
{
Step s(m,0x89efa0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efa1
{
Step s(m,0x89efa1,5);
s.put(0,4,s.load(0xa59844u,4));
s.retire();
}
// guest 0x89efa6
{
Step s(m,0x89efa6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89efa8
{
Step s(m,0x89efa8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efa9
{
Step s(m,0x89efa9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efaa
{
Step s(m,0x89efaa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89efae
{
Step s(m,0x89efae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efaf
{
Step s(m,0x89efaf,5);
s.put(4,4,0xa59840u);
s.retire();
}
// guest 0x89efb4
{
Step s(m,0x89efb4,5);
return s.call(0x89efa0,0x4f31e0,0x89efb9);
}
L89efb9:
// guest 0x89efb9
{
Step s(m,0x89efb9,6);
s.put(4,4,s.load(0xa59844u,4));
s.retire();
}
// guest 0x89efbf
{
Step s(m,0x89efbf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efc0
{
Step s(m,0x89efc0,5);
return s.call(0x89efa0,0x694fc6,0x89efc5);
}
L89efc5:
// guest 0x89efc5
{
Step s(m,0x89efc5,2);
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
// guest 0x89efc7
{
Step s(m,0x89efc7,5);
s.store(0xa59844u,4,s.reg(0,4));
s.retire();
}
// guest 0x89efcc
{
Step s(m,0x89efcc,5);
s.store(0xa59848u,4,s.reg(0,4));
s.retire();
}
// guest 0x89efd1
{
Step s(m,0x89efd1,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89efd4
{
Step s(m,0x89efd4,1);
return s.ret(0);
}
}
Transfer fn_89efe0(Machine& m,u32 pc){
switch(pc){
case 0x89efe0:goto L89efe0;
case 0x89eff2:goto L89eff2;
case 0x89f011:goto L89f011;
case 0x89f01c:goto L89f01c;
default: throw Fault{Stop::unknown_pc,pc};
}
L89efe0:
// guest 0x89efe0
{
Step s(m,0x89efe0,5);
s.put(0,4,s.load(0xa59868u,4));
s.retire();
}
// guest 0x89efe5
{
Step s(m,0x89efe5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efe6
{
Step s(m,0x89efe6,2);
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
// guest 0x89efe8
{
Step s(m,0x89efe8,2);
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
// guest 0x89efea
{
Step s(m,0x89efea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89eff5;
}
// guest 0x89efec
{
Step s(m,0x89efec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89efed
{
Step s(m,0x89efed,5);
return s.call(0x89efe0,0x694fc6,0x89eff2);
}
L89eff2:
// guest 0x89eff2
{
Step s(m,0x89eff2,3);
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
L89eff5:
// guest 0x89eff5
{
Step s(m,0x89eff5,5);
s.put(4,4,0xa59858u);
s.retire();
}
// guest 0x89effa
{
Step s(m,0x89effa,6);
s.store(0xa59868u,4,s.reg(24,4));
s.retire();
}
// guest 0x89f000
{
Step s(m,0x89f000,6);
s.store(0xa5986cu,4,s.reg(24,4));
s.retire();
}
// guest 0x89f006
{
Step s(m,0x89f006,6);
s.store(0xa59870u,4,s.reg(24,4));
s.retire();
}
// guest 0x89f00c
{
Step s(m,0x89f00c,5);
return s.call(0x89efe0,0x4f15e0,0x89f011);
}
L89f011:
// guest 0x89f011
{
Step s(m,0x89f011,5);
s.put(0,4,s.load(0xa5985cu,4));
s.retire();
}
// guest 0x89f016
{
Step s(m,0x89f016,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f017
{
Step s(m,0x89f017,5);
return s.call(0x89efe0,0x694fc6,0x89f01c);
}
L89f01c:
// guest 0x89f01c
{
Step s(m,0x89f01c,3);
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
// guest 0x89f01f
{
Step s(m,0x89f01f,6);
s.store(0xa5985cu,4,s.reg(24,4));
s.retire();
}
// guest 0x89f025
{
Step s(m,0x89f025,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x89f026
{
Step s(m,0x89f026,1);
return s.ret(0);
}
}
Transfer fn_89f170(Machine& m,u32 pc){
switch(pc){
case 0x89f170:goto L89f170;
case 0x89f183:goto L89f183;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f170:
// guest 0x89f170
{
Step s(m,0x89f170,5);
[[maybe_unused]] const Word t0=0x6a5db0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f175
{
Step s(m,0x89f175,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f177
{
Step s(m,0x89f177,2);
[[maybe_unused]] const Word t0=0x2cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f179
{
Step s(m,0x89f179,5);
[[maybe_unused]] const Word t0=0xa5a434u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f17e
{
Step s(m,0x89f17e,5);
return s.call(0x89f170,0x695149,0x89f183);
}
L89f183:
// guest 0x89f183
{
Step s(m,0x89f183,1);
return s.ret(0);
}
}
Transfer fn_89f320(Machine& m,u32 pc){
switch(pc){
case 0x89f320:goto L89f320;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f320:
// guest 0x89f320
{
Step s(m,0x89f320,10);
s.store(0xa0f720u,4,0x8a6d78u);
s.retire();
}
// guest 0x89f32a
{
Step s(m,0x89f32a,1);
return s.ret(0);
}
}
Transfer fn_89f330(Machine& m,u32 pc){
switch(pc){
case 0x89f330:goto L89f330;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f330:
// guest 0x89f330
{
Step s(m,0x89f330,10);
s.store(0xa0f72cu,4,0x8a6d78u);
s.retire();
}
// guest 0x89f33a
{
Step s(m,0x89f33a,1);
return s.ret(0);
}
}
Transfer fn_89f3a0(Machine& m,u32 pc){
switch(pc){
case 0x89f3a0:goto L89f3a0;
case 0x89f3b9:goto L89f3b9;
case 0x89f3c5:goto L89f3c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f3a0:
// guest 0x89f3a0
{
Step s(m,0x89f3a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3a1
{
Step s(m,0x89f3a1,5);
s.put(0,4,s.load(0xa5aa00u,4));
s.retire();
}
// guest 0x89f3a6
{
Step s(m,0x89f3a6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89f3a8
{
Step s(m,0x89f3a8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3a9
{
Step s(m,0x89f3a9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3aa
{
Step s(m,0x89f3aa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89f3ae
{
Step s(m,0x89f3ae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3af
{
Step s(m,0x89f3af,5);
s.put(4,4,0xa5a9fcu);
s.retire();
}
// guest 0x89f3b4
{
Step s(m,0x89f3b4,5);
return s.call(0x89f3a0,0x524170,0x89f3b9);
}
L89f3b9:
// guest 0x89f3b9
{
Step s(m,0x89f3b9,6);
s.put(4,4,s.load(0xa5aa00u,4));
s.retire();
}
// guest 0x89f3bf
{
Step s(m,0x89f3bf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3c0
{
Step s(m,0x89f3c0,5);
return s.call(0x89f3a0,0x694fc6,0x89f3c5);
}
L89f3c5:
// guest 0x89f3c5
{
Step s(m,0x89f3c5,2);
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
// guest 0x89f3c7
{
Step s(m,0x89f3c7,5);
s.store(0xa5aa00u,4,s.reg(0,4));
s.retire();
}
// guest 0x89f3cc
{
Step s(m,0x89f3cc,5);
s.store(0xa5aa04u,4,s.reg(0,4));
s.retire();
}
// guest 0x89f3d1
{
Step s(m,0x89f3d1,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89f3d4
{
Step s(m,0x89f3d4,1);
return s.ret(0);
}
}
Transfer fn_89f3e0(Machine& m,u32 pc){
switch(pc){
case 0x89f3e0:goto L89f3e0;
case 0x89f3f9:goto L89f3f9;
case 0x89f405:goto L89f405;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f3e0:
// guest 0x89f3e0
{
Step s(m,0x89f3e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3e1
{
Step s(m,0x89f3e1,5);
s.put(0,4,s.load(0xa5aa0cu,4));
s.retire();
}
// guest 0x89f3e6
{
Step s(m,0x89f3e6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89f3e8
{
Step s(m,0x89f3e8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3e9
{
Step s(m,0x89f3e9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3ea
{
Step s(m,0x89f3ea,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x89f3ee
{
Step s(m,0x89f3ee,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f3ef
{
Step s(m,0x89f3ef,5);
s.put(4,4,0xa5aa08u);
s.retire();
}
// guest 0x89f3f4
{
Step s(m,0x89f3f4,5);
return s.call(0x89f3e0,0x524230,0x89f3f9);
}
L89f3f9:
// guest 0x89f3f9
{
Step s(m,0x89f3f9,6);
s.put(4,4,s.load(0xa5aa0cu,4));
s.retire();
}
// guest 0x89f3ff
{
Step s(m,0x89f3ff,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f400
{
Step s(m,0x89f400,5);
return s.call(0x89f3e0,0x694fc6,0x89f405);
}
L89f405:
// guest 0x89f405
{
Step s(m,0x89f405,2);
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
// guest 0x89f407
{
Step s(m,0x89f407,5);
s.store(0xa5aa0cu,4,s.reg(0,4));
s.retire();
}
// guest 0x89f40c
{
Step s(m,0x89f40c,5);
s.store(0xa5aa10u,4,s.reg(0,4));
s.retire();
}
// guest 0x89f411
{
Step s(m,0x89f411,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x89f414
{
Step s(m,0x89f414,1);
return s.ret(0);
}
}
Transfer fn_89f5c0(Machine& m,u32 pc){
switch(pc){
case 0x89f5c0:goto L89f5c0;
case 0x89f5cf:goto L89f5cf;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f5c0:
// guest 0x89f5c0
{
Step s(m,0x89f5c0,5);
s.put(0,4,s.load(0xa5ae1cu,4));
s.retire();
}
// guest 0x89f5c5
{
Step s(m,0x89f5c5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89f5c7
{
Step s(m,0x89f5c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89f5d2;
}
// guest 0x89f5c9
{
Step s(m,0x89f5c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89f5ca
{
Step s(m,0x89f5ca,5);
return s.call(0x89f5c0,0x694fc6,0x89f5cf);
}
L89f5cf:
// guest 0x89f5cf
{
Step s(m,0x89f5cf,3);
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
L89f5d2:
// guest 0x89f5d2
{
Step s(m,0x89f5d2,10);
s.store(0xa5ae1cu,4,0x0u);
s.retire();
}
// guest 0x89f5dc
{
Step s(m,0x89f5dc,10);
s.store(0xa5ae20u,4,0x0u);
s.retire();
}
// guest 0x89f5e6
{
Step s(m,0x89f5e6,10);
s.store(0xa5ae24u,4,0x0u);
s.retire();
}
// guest 0x89f5f0
{
Step s(m,0x89f5f0,1);
return s.ret(0);
}
}
Transfer fn_89f9f0(Machine& m,u32 pc){
switch(pc){
case 0x89f9f0:goto L89f9f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89f9f0:
// guest 0x89f9f0
{
Step s(m,0x89f9f0,10);
s.store(0xa10bc4u,4,0x8ab574u);
s.retire();
}
// guest 0x89f9fa
{
Step s(m,0x89f9fa,1);
return s.ret(0);
}
}
Transfer fn_89faf0(Machine& m,u32 pc){
switch(pc){
case 0x89faf0:goto L89faf0;
case 0x89faff:goto L89faff;
default: throw Fault{Stop::unknown_pc,pc};
}
L89faf0:
// guest 0x89faf0
{
Step s(m,0x89faf0,5);
s.put(0,4,s.load(0xa5bb54u,4));
s.retire();
}
// guest 0x89faf5
{
Step s(m,0x89faf5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89faf7
{
Step s(m,0x89faf7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89fb02;
}
// guest 0x89faf9
{
Step s(m,0x89faf9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fafa
{
Step s(m,0x89fafa,5);
return s.call(0x89faf0,0x694fc6,0x89faff);
}
L89faff:
// guest 0x89faff
{
Step s(m,0x89faff,3);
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
L89fb02:
// guest 0x89fb02
{
Step s(m,0x89fb02,10);
s.store(0xa5bb54u,4,0x0u);
s.retire();
}
// guest 0x89fb0c
{
Step s(m,0x89fb0c,10);
s.store(0xa5bb58u,4,0x0u);
s.retire();
}
// guest 0x89fb16
{
Step s(m,0x89fb16,10);
s.store(0xa5bb5cu,4,0x0u);
s.retire();
}
// guest 0x89fb20
{
Step s(m,0x89fb20,1);
return s.ret(0);
}
}
Transfer fn_89fb40(Machine& m,u32 pc){
switch(pc){
case 0x89fb40:goto L89fb40;
case 0x89fb60:goto L89fb60;
case 0x89fb6b:goto L89fb6b;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fb40:
// guest 0x89fb40
{
Step s(m,0x89fb40,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb41
{
Step s(m,0x89fb41,5);
s.put(0,4,s.load(0xa5bb44u,4));
s.retire();
}
// guest 0x89fb46
{
Step s(m,0x89fb46,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89fb48
{
Step s(m,0x89fb48,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89fb6e;
}
// guest 0x89fb4a
{
Step s(m,0x89fb4a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x89fb4d
{
Step s(m,0x89fb4d,6);
s.put(8,4,s.load(0xa5bb48u,4));
s.retire();
}
// guest 0x89fb53
{
Step s(m,0x89fb53,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb54
{
Step s(m,0x89fb54,5);
[[maybe_unused]] const Word t0=0xa5bb40u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb59
{
Step s(m,0x89fb59,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb5a
{
Step s(m,0x89fb5a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb5b
{
Step s(m,0x89fb5b,5);
return s.call(0x89fb40,0x56b470,0x89fb60);
}
L89fb60:
// guest 0x89fb60
{
Step s(m,0x89fb60,5);
s.put(0,4,s.load(0xa5bb44u,4));
s.retire();
}
// guest 0x89fb65
{
Step s(m,0x89fb65,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fb66
{
Step s(m,0x89fb66,5);
return s.call(0x89fb40,0x694fc6,0x89fb6b);
}
L89fb6b:
// guest 0x89fb6b
{
Step s(m,0x89fb6b,3);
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
L89fb6e:
// guest 0x89fb6e
{
Step s(m,0x89fb6e,10);
s.store(0xa5bb44u,4,0x0u);
s.retire();
}
// guest 0x89fb78
{
Step s(m,0x89fb78,10);
s.store(0xa5bb48u,4,0x0u);
s.retire();
}
// guest 0x89fb82
{
Step s(m,0x89fb82,10);
s.store(0xa5bb4cu,4,0x0u);
s.retire();
}
// guest 0x89fb8c
{
Step s(m,0x89fb8c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x89fb8d
{
Step s(m,0x89fb8d,1);
return s.ret(0);
}
}
Transfer fn_89fbc0(Machine& m,u32 pc){
switch(pc){
case 0x89fbc0:goto L89fbc0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fbc0:
// guest 0x89fbc0
{
Step s(m,0x89fbc0,10);
s.store(0xa113a4u,4,0x8ab574u);
s.retire();
}
// guest 0x89fbca
{
Step s(m,0x89fbca,1);
return s.ret(0);
}
}
Transfer fn_89fbd0(Machine& m,u32 pc){
switch(pc){
case 0x89fbd0:goto L89fbd0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fbd0:
// guest 0x89fbd0
{
Step s(m,0x89fbd0,10);
s.store(0xa11370u,4,0x8ab574u);
s.retire();
}
// guest 0x89fbda
{
Step s(m,0x89fbda,1);
return s.ret(0);
}
}
Transfer fn_89fbe0(Machine& m,u32 pc){
switch(pc){
case 0x89fbe0:goto L89fbe0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fbe0:
// guest 0x89fbe0
{
Step s(m,0x89fbe0,10);
s.store(0xa1139cu,4,0x8ab574u);
s.retire();
}
// guest 0x89fbea
{
Step s(m,0x89fbea,1);
return s.ret(0);
}
}
Transfer fn_89fbf0(Machine& m,u32 pc){
switch(pc){
case 0x89fbf0:goto L89fbf0;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fbf0:
// guest 0x89fbf0
{
Step s(m,0x89fbf0,10);
s.store(0xa113a8u,4,0x8ab574u);
s.retire();
}
// guest 0x89fbfa
{
Step s(m,0x89fbfa,1);
return s.ret(0);
}
}
Transfer fn_89fc70(Machine& m,u32 pc){
switch(pc){
case 0x89fc70:goto L89fc70;
case 0x89fc7f:goto L89fc7f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fc70:
// guest 0x89fc70
{
Step s(m,0x89fc70,5);
s.put(0,4,s.load(0xa5bd10u,4));
s.retire();
}
// guest 0x89fc75
{
Step s(m,0x89fc75,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89fc77
{
Step s(m,0x89fc77,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89fc82;
}
// guest 0x89fc79
{
Step s(m,0x89fc79,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fc7a
{
Step s(m,0x89fc7a,5);
return s.call(0x89fc70,0x694fc6,0x89fc7f);
}
L89fc7f:
// guest 0x89fc7f
{
Step s(m,0x89fc7f,3);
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
L89fc82:
// guest 0x89fc82
{
Step s(m,0x89fc82,10);
s.store(0xa5bd10u,4,0x0u);
s.retire();
}
// guest 0x89fc8c
{
Step s(m,0x89fc8c,10);
s.store(0xa5bd14u,4,0x0u);
s.retire();
}
// guest 0x89fc96
{
Step s(m,0x89fc96,10);
s.store(0xa5bd18u,4,0x0u);
s.retire();
}
// guest 0x89fca0
{
Step s(m,0x89fca0,1);
return s.ret(0);
}
}
Transfer fn_89fd10(Machine& m,u32 pc){
switch(pc){
case 0x89fd10:goto L89fd10;
case 0x89fd1f:goto L89fd1f;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fd10:
// guest 0x89fd10
{
Step s(m,0x89fd10,5);
s.put(0,4,s.load(0xa5be74u,4));
s.retire();
}
// guest 0x89fd15
{
Step s(m,0x89fd15,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89fd17
{
Step s(m,0x89fd17,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89fd22;
}
// guest 0x89fd19
{
Step s(m,0x89fd19,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89fd1a
{
Step s(m,0x89fd1a,5);
return s.call(0x89fd10,0x694fc6,0x89fd1f);
}
L89fd1f:
// guest 0x89fd1f
{
Step s(m,0x89fd1f,3);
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
L89fd22:
// guest 0x89fd22
{
Step s(m,0x89fd22,10);
s.store(0xa5be74u,4,0x0u);
s.retire();
}
// guest 0x89fd2c
{
Step s(m,0x89fd2c,10);
s.store(0xa5be78u,4,0x0u);
s.retire();
}
// guest 0x89fd36
{
Step s(m,0x89fd36,10);
s.store(0xa5be7cu,4,0x0u);
s.retire();
}
// guest 0x89fd40
{
Step s(m,0x89fd40,1);
return s.ret(0);
}
}
Transfer fn_89fe20(Machine& m,u32 pc){
switch(pc){
case 0x89fe20:goto L89fe20;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fe20:
// guest 0x89fe20
{
Step s(m,0x89fe20,10);
s.store(0xa1145cu,4,0x8be8d0u);
s.retire();
}
// guest 0x89fe2a
{
Step s(m,0x89fe2a,1);
return s.ret(0);
}
}
Transfer fn_89fee0(Machine& m,u32 pc){
switch(pc){
case 0x89fee0:goto L89fee0;
case 0x89feef:goto L89feef;
default: throw Fault{Stop::unknown_pc,pc};
}
L89fee0:
// guest 0x89fee0
{
Step s(m,0x89fee0,5);
s.put(0,4,s.load(0xa5c158u,4));
s.retire();
}
// guest 0x89fee5
{
Step s(m,0x89fee5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x89fee7
{
Step s(m,0x89fee7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L89fef2;
}
// guest 0x89fee9
{
Step s(m,0x89fee9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89feea
{
Step s(m,0x89feea,5);
return s.call(0x89fee0,0x694fc6,0x89feef);
}
L89feef:
// guest 0x89feef
{
Step s(m,0x89feef,3);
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
L89fef2:
// guest 0x89fef2
{
Step s(m,0x89fef2,10);
s.store(0xa5c158u,4,0x0u);
s.retire();
}
// guest 0x89fefc
{
Step s(m,0x89fefc,10);
s.store(0xa5c15cu,4,0x0u);
s.retire();
}
// guest 0x89ff06
{
Step s(m,0x89ff06,10);
s.store(0xa5c160u,4,0x0u);
s.retire();
}
// guest 0x89ff10
{
Step s(m,0x89ff10,1);
return s.ret(0);
}
}
Transfer fn_89ff20(Machine& m,u32 pc){
switch(pc){
case 0x89ff20:goto L89ff20;
case 0x89ff2b:goto L89ff2b;
default: throw Fault{Stop::unknown_pc,pc};
}
L89ff20:
// guest 0x89ff20
{
Step s(m,0x89ff20,5);
s.put(0,4,s.load(0xa5c1d0u,4));
s.retire();
}
// guest 0x89ff25
{
Step s(m,0x89ff25,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x89ff26
{
Step s(m,0x89ff26,5);
return s.call(0x89ff20,0x694fc6,0x89ff2b);
}
L89ff2b:
// guest 0x89ff2b
{
Step s(m,0x89ff2b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x89ff2c
{
Step s(m,0x89ff2c,1);
return s.ret(0);
}
}
}
